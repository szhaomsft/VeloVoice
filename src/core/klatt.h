#pragma once
#include "klatt_params.h"
#include "resonator.h"
#include "glottal_source.h"
#include <cstdint>
#include <vector>

namespace velovoice {

struct KlattState {
    int sample_rate;
    int samples_per_frame;

    // Current frame parameters
    KlattFrame current_frame;
    KlattFrame next_frame;

    // Cascade resonators (F1-F6 + nasal pole)
    Resonator cascade_f[6];      // F1-F6
    Resonator cascade_nasal;     // nasal pole
    Resonator cascade_anti_nasal; // nasal zero (antiresonator)

    // Parallel resonators (F1-F6 + nasal + bypass)
    Resonator parallel_f[6];     // F1-F6
    Resonator parallel_nasal;
    Resonator parallel_bypass;

    // Noise low-pass
    Resonator noise_lowpass;

    // Output filter
    Resonator output_lowpass;

    // DC blocking filter
    DCBlocker dc_blocker;

    // Glottal source
    GlottalSource source;

    // Output gain and scaling
    double amp_gain;       // overall gain from dB
    double scale_wav;      // scale factor for voicing source type

    // Fade in/out for click prevention
    int fadein;            // 0-64 counter
    int fadeout;           // 64-0 counter, 0 = no fade

    // State for parallel path first-differencing
    double glotlast;

    void Init(int rate);
    void Reset();

    // Synthesize one frame of audio into output buffer
    // Returns number of samples written
    int SynthesizeFrame(const KlattFrame& frame, const KlattFrame& next,
                        int16_t* output, int max_samples);

    void StartFadeIn() { fadein = 0; }
    void StartFadeOut() { fadeout = 64; }
};

// High-level: synthesize a sequence of frames into PCM audio
std::vector<int16_t> SynthesizeFrames(const std::vector<KlattFrame>& frames, int sample_rate);

} // namespace velovoice
