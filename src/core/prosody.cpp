#include "prosody.h"
#include <cmath>
#include <algorithm>

namespace velovoice {

ProsodyModel::ProsodyModel() {
    m_params.rate_multiplier = 1.0f;
    m_params.pitch_base_hz = 120.0f;
    m_params.pitch_range = 30.0f;
    m_params.volume = 1.0f;
}

double ProsodyModel::CompressDuration(double base_ms, Phoneme ph, bool word_initial) const {
    double rate = static_cast<double>(m_params.rate_multiplier);
    if (rate <= 1.0) return base_ms;

    const PhonemeInfo& info = GetPhonemeInfo(ph);
    double min_dur = static_cast<double>(info.min_dur_ms);

    // Basic compression
    double compressed = base_ms / rate;

    // Non-linear compression for high speeds (>3x)
    if (rate > 3.0) {
        if (IsVowel(ph)) {
            // Vowels compress MORE (they carry less temporal info)
            compressed *= 0.7;
        }
        if (word_initial && IsConsonant(ph)) {
            // Word-initial consonants are slightly protected
            compressed *= 1.3;
        }
        if (IsStop(ph)) {
            // Stop bursts need minimum time
            double burst_min = 5.0;
            if (compressed < burst_min + 5.0) {
                compressed = burst_min + 5.0;
            }
        }
        if (IsFricative(ph)) {
            // Fricatives need minimum noise duration
            compressed = std::max(compressed, 15.0);
        }
    }

    // Clamp to absolute minimum
    compressed = std::max(compressed, min_dur);

    return compressed;
}

uint16_t ProsodyModel::ComputeDuration(Phoneme ph, uint8_t stress, bool pre_pausal,
                                         bool word_initial) const {
    const PhonemeInfo& info = GetPhonemeInfo(ph);
    double dur = static_cast<double>(info.default_dur_ms);

    // Silence/pause handling
    if (IsSilence(ph)) {
        double pause_dur = dur / static_cast<double>(m_params.rate_multiplier);
        return static_cast<uint16_t>(std::max(pause_dur, 5.0));
    }

    // Stress modification
    if (stress == 1 && IsVowel(ph)) {
        dur *= 1.3;  // primary stress: longer
    } else if (stress == 0 && IsVowel(ph)) {
        dur *= 0.85; // unstressed: shorter
    }

    // Pre-pausal lengthening
    if (pre_pausal && IsVowel(ph)) {
        dur *= 1.4;
    }

    // Apply rate compression
    dur = CompressDuration(dur, ph, word_initial);

    return static_cast<uint16_t>(std::max(dur, 1.0));
}

std::vector<PhonemeEvent> ProsodyModel::ApplyProsody(
    const std::vector<Phoneme>& phonemes,
    const std::vector<ProsodyType>& sentence_marks,
    uint32_t base_source_offset) {

    std::vector<PhonemeEvent> events;
    if (phonemes.empty()) return events;

    int total = static_cast<int>(phonemes.size());

    // Determine if this is a question (for pitch contour)
    bool is_question = false;
    for (auto& m : sentence_marks) {
        if (m == ProsodyType::QUESTION) {
            is_question = true;
            break;
        }
    }

    // Pitch parameters
    float base_f0 = m_params.pitch_base_hz;
    float range = m_params.pitch_range;

    // Reduce pitch range at high speeds
    float rate = m_params.rate_multiplier;
    if (rate > 2.0f) {
        range /= std::sqrt(rate / 2.0f);
    }

    // Simple stress assignment: heuristic based on position
    // In a real system, this would use lexical stress from the dictionary
    // For now: first vowel in content words gets primary stress
    std::vector<uint8_t> stress(total, 0);
    bool found_stressed = false;
    for (int i = 0; i < total; i++) {
        if (IsVowel(phonemes[i]) && !found_stressed) {
            stress[i] = 1; // primary stress on first vowel
            found_stressed = true;
        }
    }

    // Generate events with pitch contour
    for (int i = 0; i < total; i++) {
        PhonemeEvent ev;
        ev.phoneme = phonemes[i];
        ev.stress = stress[i];
        ev.source_offset = base_source_offset;

        // Position info
        bool word_initial = (i == 0 || IsSilence(phonemes[i > 0 ? i - 1 : 0]));
        bool pre_pausal = (i == total - 1 || (i + 1 < total && IsSilence(phonemes[i + 1])));

        // Duration
        ev.duration_ms = ComputeDuration(phonemes[i], stress[i], pre_pausal, word_initial);

        // Pitch contour (declination model)
        float progress = static_cast<float>(i) / static_cast<float>(total);

        // Base declination: pitch falls linearly over the utterance
        float declination = base_f0 + range * 0.3f - range * 0.5f * progress;

        // Stress-related pitch accent
        float accent = 0.0f;
        if (stress[i] == 1 && IsVowel(phonemes[i])) {
            accent = range * 0.15f;
        }

        float f0_start = declination + accent;
        float f0_end = declination + accent * 0.5f;

        // Question intonation: rise on final stressed syllable
        if (is_question && progress > 0.7f && IsVowel(phonemes[i])) {
            f0_start += range * 0.3f;
            f0_end += range * 0.5f;
        }

        // Final fall for declarative
        if (!is_question && progress > 0.85f) {
            f0_end -= range * 0.2f * (progress - 0.85f) / 0.15f;
        }

        // Silence has no pitch
        if (IsSilence(phonemes[i])) {
            f0_start = 0.0f;
            f0_end = 0.0f;
        }

        // Store as 0.1 Hz units (multiply by 10)
        ev.f0_start_hz = static_cast<int16_t>(f0_start * 10.0f);
        ev.f0_end_hz = static_cast<int16_t>(f0_end * 10.0f);
        ev.position = 0;

        events.push_back(ev);
    }

    return events;
}

} // namespace velovoice
