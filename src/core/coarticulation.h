#pragma once
#include "phoneme.h"
#include "klatt_params.h"
#include <vector>

namespace velovoice {

// Phoneme event with timing and prosody information
struct PhonemeEvent {
    Phoneme phoneme;
    uint16_t duration_ms;
    int16_t f0_start_hz;    // pitch at onset (in 0.1 Hz units for KlattFrame)
    int16_t f0_end_hz;      // pitch at offset
    uint8_t stress;          // 0=unstressed, 1=primary, 2=secondary
    uint8_t position;        // position flags
    uint32_t source_offset;  // character offset in original text
};

// Generate KlattFrame sequence from phoneme events with coarticulation
std::vector<KlattFrame> ApplyCoarticulation(const std::vector<PhonemeEvent>& phonemes);

} // namespace velovoice
