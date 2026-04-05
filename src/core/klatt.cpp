#include "klatt.h"
#include <cmath>
#include <algorithm>
#include <cstring>

namespace velovoice {

// Parallel formant amplitude scaling factors (from espeak-ng)
// These are much smaller for higher formants to prevent excessive energy
static const double amp_par_factor[7] = { 0.6, 0.4, 0.15, 0.06, 0.04, 0.022, 0.03 };

void KlattState::Init(int rate) {
    sample_rate = rate;
    samples_per_frame = SAMPLES_PER_FRAME;

    source.Init(static_cast<double>(rate));

    // Initialize resonators
    for (int i = 0; i < 6; i++) {
        cascade_f[i].Reset();
        parallel_f[i].Reset();
    }
    cascade_nasal.Reset();
    cascade_anti_nasal.Reset();
    parallel_nasal.Reset();
    parallel_bypass.Reset();
    noise_lowpass.Reset();
    output_lowpass.Reset();
    dc_blocker.Reset();

    // Output filter: DC to Nyquist (like espeak-ng)
    output_lowpass.SetFreqBW(0.0, rate / 2.0, rate);

    amp_gain = 1.0;
    scale_wav = 45.0;  // natural source scale factor (from espeak-ng)

    fadein = 64;  // already faded in
    fadeout = 0;  // no fadeout
    glotlast = 0.0;

    memset(&current_frame, 0, sizeof(KlattFrame));
    memset(&next_frame, 0, sizeof(KlattFrame));
}

void KlattState::Reset() {
    for (int i = 0; i < 6; i++) {
        cascade_f[i].Reset();
        parallel_f[i].Reset();
    }
    cascade_nasal.Reset();
    cascade_anti_nasal.Reset();
    parallel_nasal.Reset();
    parallel_bypass.Reset();
    noise_lowpass.Reset();
    output_lowpass.Reset();
    dc_blocker.Reset();
    source.Init(static_cast<double>(sample_rate));
    glotlast = 0.0;
}

int KlattState::SynthesizeFrame(const KlattFrame& frame, const KlattFrame& next,
                                 int16_t* output, int max_samples) {
    int nsamples = std::min(samples_per_frame, max_samples);
    double sr = static_cast<double>(sample_rate);

    // ----- FRAME INIT (matches espeak-ng frame_init) -----

    // F0 in 0.1Hz units
    double f0hz10 = static_cast<double>(frame.F0);

    // Voicing amplitude (subtract 7 dB like espeak-ng for headroom)
    int16_t av_db = frame.AV - 7;
    if (av_db < 0) av_db = 0;

    // Source amplitudes (espeak-ng scaling factors)
    double amp_aspir = dBtoLinear(frame.AH) * 0.05;
    double amp_frica = dBtoLinear(frame.AF) * 0.25;
    double amp_voice = dBtoLinear(av_db);
    double amp_bypas = dBtoLinear(frame.AB) * 0.05;

    // Parallel formant amplitudes with scaling factors
    double amp_par[7];
    amp_par[0] = dBtoLinear(frame.AN) * amp_par_factor[0];  // nasal
    amp_par[1] = dBtoLinear(frame.A1) * amp_par_factor[1];
    amp_par[2] = dBtoLinear(frame.A2) * amp_par_factor[2];
    amp_par[3] = dBtoLinear(frame.A3) * amp_par_factor[3];
    amp_par[4] = dBtoLinear(frame.A4) * amp_par_factor[4];
    amp_par[5] = dBtoLinear(frame.A5) * amp_par_factor[5];
    amp_par[6] = 0.0;  // A6 not commonly used

    // Overall gain - scale output to fill 16-bit range
    // espeak-ng uses amp_gain0 * wdata->amplitude where amplitude~100-200
    // We apply a combined gain factor here
    int16_t gain_db = 57;  // default gain level
    amp_gain = 180.0 * dBtoLinear(gain_db) / scale_wav;

    // Set pitch on glottal source
    if (f0hz10 > 0) {
        double f0_hz = f0hz10 / 10.0;
        source.SetPitch(f0_hz);
    }

    // Set open quotient
    if (frame.Kopen > 0) {
        source.SetOpenQuotient(frame.Kopen);
    }

    // Set spectral tilt
    source.SetTilt(static_cast<double>(frame.TLTdb));

    // Set voicing amplitude on source
    source.voicing_amp = amp_voice;
    source.aspiration_amp = amp_aspir;
    source.frication_amp = amp_frica;
    source.breathiness_amp = dBtoLinear(frame.AH) * 0.1;

    // Set cascade formant resonators
    cascade_f[0].SetFreqBW(frame.F1, frame.B1, sr);
    cascade_f[1].SetFreqBW(frame.F2, frame.B2, sr);
    cascade_f[2].SetFreqBW(frame.F3, frame.B3, sr);
    cascade_f[3].SetFreqBW(frame.F4, frame.B4, sr);
    cascade_f[4].SetFreqBW(frame.F5, frame.B5, sr);

    // Nasal resonators
    double fnp = frame.FNP > 0 ? frame.FNP : 250.0;
    double bnp = frame.BNP > 0 ? frame.BNP : 100.0;
    double fnz = frame.FNZ > 0 ? frame.FNZ : 250.0;
    double bnz = frame.BNZ > 0 ? frame.BNZ : 100.0;
    cascade_nasal.SetFreqBW(fnp, bnp, sr);
    // Anti-resonator uses proper inverted coefficients
    cascade_anti_nasal.SetAntiFreqBW(fnz, bnz, sr);

    // Set parallel resonators with amplitude baked in
    parallel_f[0].SetFreqBW(frame.F1, frame.B1, sr);
    parallel_nasal.SetFreqBW(fnp, bnp, sr);
    for (int ix = 1; ix < 6; ix++) {
        int16_t ff = 0, bb = 0;
        switch (ix) {
            case 1: ff = frame.F2; bb = frame.B2; break;
            case 2: ff = frame.F3; bb = frame.B3; break;
            case 3: ff = frame.F4; bb = frame.B4; break;
            case 4: ff = frame.F5; bb = frame.B5; break;
            case 5: ff = frame.F6 > 0 ? frame.F6 : 4500; bb = frame.B6 > 0 ? frame.B6 : 200; break;
        }
        parallel_f[ix].SetFreqBW(ff, bb, sr);
    }

    // ----- MAIN SYNTHESIS LOOP -----
    for (int i = 0; i < nsamples; i++) {
        // 1. Generate noise (LP filtered)
        double noise = source.TickNoise();

        // Amplitude modulate noise during second half of glottal period
        // (reduces noise during closed phase for cleaner voicing)
        if (source.nper > source.nmod)
            noise *= 0.5;

        // 2. Compute frication noise
        double frics = amp_frica * noise;

        // 3. Generate voicing waveform (4x oversampled internally)
        double voice = source.TickVoiced();

        // 4. Set voicing output
        double glotout = voice;
        double par_glotout = voice;

        // 5. Add aspiration to voicing
        double aspiration = amp_aspir * noise;
        glotout += aspiration;
        par_glotout += aspiration;

        // 6. CASCADE PATH (for voiced sounds)
        double out = 0.0;
        if (frame.synth_model != 1) {  // not ALL_PARALLEL
            double casc_in = glotout;

            // Nasal anti-resonator -> nasal pole
            casc_in = cascade_anti_nasal.AntiTick(casc_in);
            casc_in = cascade_nasal.Tick(casc_in);

            // Cascade formants F5 -> F4 -> F3 -> F2 -> F1
            casc_in = cascade_f[4].Tick(casc_in);
            casc_in = cascade_f[3].Tick(casc_in);
            casc_in = cascade_f[2].Tick(casc_in);
            casc_in = cascade_f[1].Tick(casc_in);
            out = cascade_f[0].Tick(casc_in);
        }

        // 7. PARALLEL PATH
        // F1 and nasal pole excited by voicing source
        double sourc = par_glotout;
        out += parallel_f[0].Tick(sourc) * amp_par[1];
        out += parallel_nasal.Tick(sourc) * amp_par[0];

        // F2-F6: excited by frication + first difference of voicing
        // First differencing adds high-frequency energy needed for consonants
        sourc = frics + par_glotout - glotlast;
        glotlast = par_glotout;

        // Alternating sign summation (espeak-ng convention)
        for (int ix = 1; ix < 6; ix++) {
            out = parallel_f[ix].Tick(sourc) * amp_par[ix + 1] - out;
        }

        // Bypass path
        double outbypas = amp_bypas * sourc;
        out = outbypas - out;

        // 8. Output filter
        out = output_lowpass.Tick(out);

        // 9. Apply gain
        double temp = out * amp_gain;

        // 10. Fade in (prevent click at start)
        if (fadein < 64) {
            temp = (temp * fadein) / 64.0;
            fadein++;
        }

        // 11. Fade out (prevent click at end)
        if (fadeout > 0) {
            fadeout--;
            temp = (temp * fadeout) / 64.0;
        }

        // 12. DC blocking
        temp = dc_blocker.Tick(temp);

        // 13. Clip to 16-bit range
        int32_t s = static_cast<int32_t>(temp);
        if (s > 32767) s = 32767;
        if (s < -32768) s = -32768;
        output[i] = static_cast<int16_t>(s);
    }

    return nsamples;
}

std::vector<int16_t> SynthesizeFrames(const std::vector<KlattFrame>& frames, int sample_rate) {
    if (frames.empty()) return {};

    KlattState state;
    state.Init(sample_rate);
    state.StartFadeIn();

    std::vector<int16_t> pcm;
    pcm.reserve(frames.size() * SAMPLES_PER_FRAME);

    int16_t buffer[SAMPLES_PER_FRAME];

    for (size_t i = 0; i < frames.size(); i++) {
        const KlattFrame& cur = frames[i];
        const KlattFrame& nxt = (i + 1 < frames.size()) ? frames[i + 1] : frames[i];

        // Start fade-out on last frame
        if (i == frames.size() - 1) {
            state.StartFadeOut();
        }

        int n = state.SynthesizeFrame(cur, nxt, buffer, SAMPLES_PER_FRAME);
        pcm.insert(pcm.end(), buffer, buffer + n);
    }

    return pcm;
}

} // namespace velovoice
