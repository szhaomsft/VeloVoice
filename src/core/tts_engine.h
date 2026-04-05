#pragma once
#include "text_normalizer.h"
#include "letter_to_phoneme.h"
#include "prosody.h"
#include "coarticulation.h"
#include "klatt.h"
#include "audio_buffer.h"
#include <functional>
#include <atomic>
#include <vector>
#include <cstdint>

namespace velovoice {

// Audio callback: receives PCM samples, text offset. Return false to stop.
using AudioCallback = std::function<bool(const int16_t* samples, size_t count, size_t text_offset)>;

class TTSEngine {
public:
    TTSEngine();
    ~TTSEngine();

    // Configuration
    void SetRate(float rate_multiplier);   // 1.0 to 8.0
    void SetPitch(float pitch_hz);         // base F0 (50-500 Hz)
    void SetVolume(float volume);          // 0.0 to 1.0
    void SetVerbosity(SymbolVerbosity v);

    float GetRate() const;
    float GetPitch() const;
    float GetVolume() const;

    // Main synthesis: text -> audio via callback
    // Returns true if completed, false if interrupted
    bool Synthesize(const wchar_t* text, size_t length, AudioCallback callback);

    // Synthesize to PCM buffer (convenience)
    std::vector<int16_t> SynthesizeToBuffer(const wchar_t* text, size_t length);

    // Interrupt synthesis
    void Stop();

    // Get phonemes for debugging
    std::vector<Phoneme> GetPhonemes(const wchar_t* text, size_t length);

private:
    TextNormalizer  m_normalizer;
    LetterToPhoneme m_lts;
    ProsodyModel    m_prosody;
    KlattState      m_klatt;

    std::atomic<bool> m_stop_requested;
    float m_volume;

    // Internal pipeline
    std::vector<Phoneme> TokensToPhonemes(const std::vector<NormalizedToken>& tokens,
                                           std::vector<ProsodyType>& prosody_marks);
};

// Write PCM data to a WAV file
bool WriteWAV(const char* filename, const int16_t* samples, size_t count, int sample_rate);

} // namespace velovoice
