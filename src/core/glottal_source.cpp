#include "glottal_source.h"
#include <cmath>
#include <cstdlib>

namespace velovoice {

// B0 table from Klatt (1980) / espeak-ng: controls glottal pulse shape
// as a function of open phase duration (nopen from 40 to 263 in 4x samples)
// B0[nopen-40] = 1920000 / (nopen * nopen)
static const short B0[224] = {
    1200,1142,1088,1038,991,948,907,869,833,799,768,738,710,683,658,
    634, 612, 590, 570,551,533,515,499,483,468,454,440,427,415,403,
    391, 380, 370, 360,350,341,332,323,315,307,300,292,285,278,272,
    265, 259, 253, 247,242,237,231,226,221,217,212,208,204,199,195,
    192, 188, 184, 180,177,174,170,167,164,161,158,155,153,150,147,
    145, 142, 140, 137,135,133,131,128,126,124,122,120,119,117,115,
    113, 111, 110, 108,106,105,103,102,100, 99, 97, 96, 95, 93, 92, 91, 90,
     88,  87,  86,  85, 84, 83, 82, 80, 79, 78, 77, 76, 75, 75, 74, 73, 72, 71,
     70,  69,  68,  68, 67, 66, 65, 64, 64, 63, 62, 61, 61, 60, 59, 59, 58, 57,
     57,  56,  56,  55, 55, 54, 54, 53, 53, 52, 52, 51, 51, 50, 50, 49, 49, 48, 48,
     47,  47,  46,  46, 45, 45, 44, 44, 43, 43, 42, 42, 41, 41, 41, 41, 40, 40,
     39,  39,  38,  38, 38, 38, 37, 37, 36, 36, 36, 36, 35, 35, 35, 35, 34, 34, 33,
     33,  33,  33,  32, 32, 32, 32, 31, 31, 31, 31, 30, 30, 30, 30, 29, 29, 29, 29,
     28,  28,  28,  28, 27, 27
};

void GlottalSource::Init(double sr) {
    sample_rate = sr;

    // Default pitch 120 Hz, T0 in 4x samples
    T0 = static_cast<int32_t>((4.0 * sr) / 120.0);
    nper = 0;
    nopen = static_cast<int32_t>(T0 * 0.55);
    nmod = T0;

    pulse_shape_a = 0.0;
    pulse_shape_b = 0.0;

    noise_seed = 12345;
    nrand = 0.0;
    noise_last = 0.0;

    voicing_amp = 0.0;
    aspiration_amp = 0.0;
    frication_amp = 0.0;
    breathiness_amp = 0.0;

    tilt_decay = 0.0;
    tilt_onemd = 1.0;
    voice_last = 0.0;

    // Low-pass filter for 4x downsampling
    // f = 0.09 * samrate, bw = 0.06 * samrate (from espeak-ng)
    downsample_lp.Reset();
    double lp_freq = 0.09 * sr;
    double lp_bw = 0.06 * sr;
    downsample_lp.SetFreqBW(lp_freq, lp_bw, sr * 4.0);
}

void GlottalSource::SetPitch(double f0_hz) {
    if (f0_hz < 50.0) f0_hz = 50.0;
    if (f0_hz > 500.0) f0_hz = 500.0;
    T0 = static_cast<int32_t>((4.0 * sample_rate) / f0_hz);
    if (T0 < 8) T0 = 8;
}

void GlottalSource::SetOpenQuotient(int kopen) {
    // kopen is the Klatt parameter (0-100 representing percentage)
    // nopen = 4 * kopen (in 4x oversampled domain), clamped to [40, 263]
    nopen = 4 * kopen;
    if (nopen < 40) nopen = 40;
    if (nopen > 263) nopen = 263;
    if (nopen >= T0 - 1) nopen = T0 - 2;
}

void GlottalSource::SetTilt(double tilt_db) {
    // espeak-ng approach: 1-pole filter for spectral tilt
    // voice = voice * onemd + vlast * decay
    tilt_decay = 0.033 * tilt_db;
    if (tilt_decay > 0.0)
        tilt_onemd = 1.0 - tilt_decay;
    else {
        tilt_onemd = 1.0;
        tilt_decay = 0.0;
    }
}

void GlottalSource::PitchSyncReset() {
    // Clamp nopen
    if (nopen >= T0 - 1) nopen = T0 - 2;
    if (nopen < 40) nopen = 40;

    // Set glottal pulse shape from B0 table
    int idx = nopen - 40;
    if (idx < 0) idx = 0;
    if (idx > 223) idx = 223;
    pulse_shape_b = static_cast<double>(B0[idx]);
    pulse_shape_a = (pulse_shape_b * nopen) * 0.333;

    // Set noise modulation point: reduce noise in second half of glottal cycle
    nmod = T0;
    if (voicing_amp > 0.0)
        nmod = T0 >> 1;
}

double GlottalSource::TickVoiced() {
    // Run 4x oversampled glottal source, then downsample
    static double vwave = 0.0;
    double voice = 0.0;

    for (int n4 = 0; n4 < 4; n4++) {
        // Natural source: LF model glottal flow derivative
        // vwave accumulates to form the differentiated glottal flow
        if (nper < nopen) {
            pulse_shape_a -= pulse_shape_b;
            vwave += pulse_shape_a;
            voice = vwave * 0.028;
        } else {
            vwave = 0.0;
            voice = 0.0;
        }

        // Reset at end of pitch period
        if (nper >= T0) {
            nper = 0;
            PitchSyncReset();
        }

        // Low-pass filter before downsampling (anti-aliasing)
        voice = downsample_lp.Tick(voice);

        nper++;
    }

    // Apply spectral tilt (1-pole IIR)
    voice = voice * tilt_onemd + voice_last * tilt_decay;
    voice_last = voice;

    // Add breathiness during open phase (use raw noise, not LP filtered)
    if (nper < nopen) {
        voice += breathiness_amp * nrand;
    }

    // Apply voicing amplitude
    voice *= voicing_amp;

    return voice;
}

double GlottalSource::TickNoise() {
    // Generate raw noise
    TickNoiseRaw();

    // LP filtered noise: output = input + 0.75 * lastoutput (espeak-ng)
    double noise = nrand + 0.75 * noise_last;
    noise_last = noise;

    return noise;
}

double GlottalSource::TickNoiseRaw() {
    // Random number in [-8191, 8191] range (espeak-ng convention)
    noise_seed = noise_seed * 1664525u + 1013904223u;
    // Scale to [-8191, 8191]
    nrand = static_cast<double>(static_cast<int32_t>(noise_seed >> 16)) / 4.0;
    return nrand;
}

} // namespace velovoice
