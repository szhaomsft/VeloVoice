#pragma once
#include "resonator.h"
#include <cstdint>

namespace velovoice {

// Glottal excitation source - generates voiced pulses and noise
// Uses 4x oversampling for the glottal source (like espeak-ng) to reduce
// quantization noise, especially for higher-pitched voices.
struct GlottalSource {
    // Pitch tracking (in 4x oversampled domain)
    int32_t T0;                  // pitch period in 4x samples
    int32_t nper;                // position within current period (4x samples)
    int32_t nopen;               // open phase duration (4x samples)
    int32_t nmod;                // modulation point for noise reduction

    // Waveform shape (LF model parameters, reset pitch-synchronously)
    double pulse_shape_a;
    double pulse_shape_b;

    // Noise generator state
    uint32_t noise_seed;
    double nrand;                // current raw noise value (unfiltered)
    double noise_last;           // previous filtered noise (for LP pole)

    // Output amplitudes
    double voicing_amp;          // AV: voicing amplitude (linear)
    double aspiration_amp;       // AH: aspiration amplitude (linear)
    double frication_amp;        // AF: frication amplitude (linear)
    double breathiness_amp;      // breathiness during open phase

    // Spectral tilt (1-pole IIR: voice = voice*onemd + vlast*decay)
    double tilt_decay;
    double tilt_onemd;
    double voice_last;           // previous voice sample for tilt filter

    // Low-pass filter for 4x downsampling
    Resonator downsample_lp;

    // Sample rate
    double sample_rate;

    void Init(double sr);
    void SetPitch(double f0_hz);
    void SetOpenQuotient(int kopen);   // kopen = open phase as Klatt parameter
    void SetTilt(double tilt_db);
    void PitchSyncReset();             // reset at start of each pitch period

    // Generate one output sample of glottal excitation (runs 4x internally)
    double TickVoiced();

    // Generate one sample of noise (LP filtered)
    double TickNoise();

    // Generate raw unfiltered noise sample
    double TickNoiseRaw();
};

} // namespace velovoice
