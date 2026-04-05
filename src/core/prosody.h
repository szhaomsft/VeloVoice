#pragma once
#include "phoneme.h"
#include "coarticulation.h"
#include "text_normalizer.h"
#include <vector>

namespace velovoice {

struct ProsodyParams {
    float rate_multiplier;   // 1.0 = normal, 8.0 = max speed
    float pitch_base_hz;     // base fundamental frequency
    float pitch_range;       // pitch variation range (Hz)
    float volume;            // 0.0 to 1.0
};

class ProsodyModel {
public:
    ProsodyModel();

    void SetParams(const ProsodyParams& params) { m_params = params; }
    ProsodyParams& GetParams() { return m_params; }
    const ProsodyParams& GetParams() const { return m_params; }

    // Apply prosody (duration, pitch) to a phoneme sequence
    // Takes the raw phoneme list and prosody marks from normalization
    std::vector<PhonemeEvent> ApplyProsody(
        const std::vector<Phoneme>& phonemes,
        const std::vector<ProsodyType>& sentence_marks,
        uint32_t base_source_offset = 0);

    // Compute duration for a single phoneme at current rate
    uint16_t ComputeDuration(Phoneme ph, uint8_t stress, bool pre_pausal,
                              bool word_initial) const;

private:
    ProsodyParams m_params;

    // Non-linear duration compression for high-speed operation
    double CompressDuration(double base_ms, Phoneme ph, bool word_initial) const;
};

} // namespace velovoice
