#pragma once
#include "phoneme.h"
#include "klatt_params.h"

namespace velovoice {

// Formant target for a phoneme at its steady-state center
struct PhonemeFormants {
    Phoneme phoneme;

    // Formant frequencies (Hz)
    int16_t F1, F2, F3, F4, F5;

    // Formant bandwidths (Hz)
    int16_t B1, B2, B3, B4, B5;

    // Source parameters (dB)
    int16_t AV;    // voicing amplitude
    int16_t AH;    // aspiration
    int16_t AF;    // frication

    // Parallel amplitudes (dB)
    int16_t A1, A2, A3, A4, A5;
    int16_t AN;    // nasal

    // Nasalization
    int16_t FNP, FNZ;
    int16_t BNP, BNZ;

    // Spectral tilt and open quotient
    int16_t TLTdb;
    int16_t Kopen;

    // Synthesis model: 0=cascade, 1=parallel, 2=mixed
    uint8_t synth_model;
};

// Get formant targets for a phoneme
const PhonemeFormants& GetFormants(Phoneme ph);

} // namespace velovoice
