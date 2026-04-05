#pragma once
#include <cstdint>
#include <cmath>

namespace velovoice {

// Audio parameters
static constexpr int SAMPLE_RATE = 22050;     // Match espeak-ng default
static constexpr int SAMPLES_PER_FRAME = 64;  // ~2.9ms per frame at 22050Hz
static constexpr double FRAME_DURATION_MS = (1000.0 * SAMPLES_PER_FRAME) / SAMPLE_RATE;

// One frame of Klatt synthesizer parameters
struct KlattFrame {
    // Fundamental frequency (Hz * 10, i.e. 0.1Hz units)
    int16_t F0;

    // Formant frequencies (Hz)
    int16_t F1, F2, F3, F4, F5, F6;

    // Formant bandwidths (Hz)
    int16_t B1, B2, B3, B4, B5, B6;

    // Nasal formant and anti-formant
    int16_t FNP;   // nasal pole frequency
    int16_t BNP;   // nasal pole bandwidth
    int16_t FNZ;   // nasal zero frequency
    int16_t BNZ;   // nasal zero bandwidth

    // Source amplitudes (dB, 0-87)
    int16_t AV;    // voicing amplitude
    int16_t AH;    // aspiration amplitude
    int16_t AF;    // frication amplitude

    // Parallel branch amplitudes (dB)
    int16_t A1, A2, A3, A4, A5, A6;
    int16_t AN;    // parallel nasal amplitude
    int16_t AB;    // bypass path amplitude

    // Source characteristics
    int16_t Kopen; // glottal open quotient (Klatt parameter, 10-65 typical)
    int16_t TLTdb; // spectral tilt (dB)

    // Synthesis model: 0=cascade, 1=parallel, 2=mixed
    uint8_t synth_model;
};

// Convert dB to linear amplitude using espeak-ng's lookup table
// 87 dB -> 32767 (max), 81 dB -> 16384 (6 dB down = 0.5x), 0 dB -> 0
// Returns value scaled by 0.001 to give range [0, ~32.767]
inline double dBtoLinear(int16_t dB) {
    static const short amptable[88] = {
           0,     0,     0,     0,     0,     0,     0,    0,     0,    0,   0,   0,  0, 6, 7,
           8,     9,    10,    11,    13,    14,    16,   18,    20,   22,  25,  28, 32,
          35,    40,    45,    51,    57,    64,    71,   80,    90,  101, 114, 128,
         142,   159,   179,   202,   227,   256,   284,  318,   359,  405,
         455,   512,   568,   638,   719,   881,   911, 1024,  1137, 1276,
        1438,  1622,  1823,  2048,  2273,  2552,  2875, 3244,  3645,
        4096,  4547,  5104,  5751,  6488,  7291,  8192, 9093, 10207,
       11502, 12976, 14582, 16384, 18350, 20644, 23429,
       26214, 29491, 32767
    };

    if (dB < 0 || dB > 87) return 0.0;
    return static_cast<double>(amptable[dB]) * 0.001;
}

} // namespace velovoice
