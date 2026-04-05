#include "tts_engine.h"
#include "../util/log.h"
#include <cmath>
#include <cstring>
#include <algorithm>

namespace velovoice {

TTSEngine::TTSEngine() : m_stop_requested(false), m_volume(1.0f) {
    m_klatt.Init(SAMPLE_RATE);
    m_prosody.GetParams().rate_multiplier = 1.0f;
    m_prosody.GetParams().pitch_base_hz = 120.0f;
    m_prosody.GetParams().pitch_range = 30.0f;
    m_prosody.GetParams().volume = 1.0f;
}

TTSEngine::~TTSEngine() {}

void TTSEngine::SetRate(float rate) {
    rate = std::max(0.5f, std::min(rate, 8.0f));
    m_prosody.GetParams().rate_multiplier = rate;
    m_normalizer.SetHighSpeedMode(rate > 4.0f);
}

void TTSEngine::SetPitch(float pitch_hz) {
    pitch_hz = std::max(50.0f, std::min(pitch_hz, 500.0f));
    m_prosody.GetParams().pitch_base_hz = pitch_hz;
}

void TTSEngine::SetVolume(float volume) {
    m_volume = std::max(0.0f, std::min(volume, 1.0f));
    m_prosody.GetParams().volume = m_volume;
}

float TTSEngine::GetRate() const { return m_prosody.GetParams().rate_multiplier; }
float TTSEngine::GetPitch() const { return m_prosody.GetParams().pitch_base_hz; }
float TTSEngine::GetVolume() const { return m_volume; }

void TTSEngine::SetVerbosity(SymbolVerbosity v) {
    m_normalizer.SetVerbosity(v);
}

void TTSEngine::Stop() {
    m_stop_requested.store(true);
}

std::vector<Phoneme> TTSEngine::TokensToPhonemes(
    const std::vector<NormalizedToken>& tokens,
    std::vector<ProsodyType>& prosody_marks) {

    std::vector<Phoneme> phonemes;

    for (const auto& tok : tokens) {
        switch (tok.type) {
            case TokenType::WORD:
            case TokenType::NUMBER_WORD:
            case TokenType::SYMBOL_NAME:
            case TokenType::CASING_PREFIX: {
                // Convert text to phonemes via LTS
                auto ph = m_lts.WordToPhonemes(tok.text);
                if (!ph.empty()) {
                    phonemes.insert(phonemes.end(), ph.begin(), ph.end());
                    // Add brief pause between words
                    phonemes.push_back(Phoneme::PAUSE);
                }
                break;
            }
            case TokenType::SILENCE: {
                // Insert silence phoneme
                phonemes.push_back(Phoneme::SIL);
                if (tok.prosody != ProsodyType::NONE) {
                    prosody_marks.push_back(tok.prosody);
                }
                break;
            }
            case TokenType::SPELLED_WORD: {
                // Spell each letter individually
                for (wchar_t ch : tok.text) {
                    std::wstring letter_name;
                    switch (towlower(ch)) {
                        case L'a': letter_name = L"ay"; break;
                        case L'b': letter_name = L"bee"; break;
                        case L'c': letter_name = L"see"; break;
                        case L'd': letter_name = L"dee"; break;
                        case L'e': letter_name = L"ee"; break;
                        case L'f': letter_name = L"ef"; break;
                        case L'g': letter_name = L"jee"; break;
                        case L'h': letter_name = L"aych"; break;
                        case L'i': letter_name = L"eye"; break;
                        case L'j': letter_name = L"jay"; break;
                        case L'k': letter_name = L"kay"; break;
                        case L'l': letter_name = L"el"; break;
                        case L'm': letter_name = L"em"; break;
                        case L'n': letter_name = L"en"; break;
                        case L'o': letter_name = L"oh"; break;
                        case L'p': letter_name = L"pee"; break;
                        case L'q': letter_name = L"cue"; break;
                        case L'r': letter_name = L"ar"; break;
                        case L's': letter_name = L"es"; break;
                        case L't': letter_name = L"tee"; break;
                        case L'u': letter_name = L"you"; break;
                        case L'v': letter_name = L"vee"; break;
                        case L'w': letter_name = L"double you"; break;
                        case L'x': letter_name = L"ex"; break;
                        case L'y': letter_name = L"why"; break;
                        case L'z': letter_name = L"zed"; break;
                        default: continue;
                    }
                    auto ph = m_lts.WordToPhonemes(letter_name);
                    phonemes.insert(phonemes.end(), ph.begin(), ph.end());
                    phonemes.push_back(Phoneme::PAUSE);
                }
                break;
            }
            default:
                break;
        }
    }

    return phonemes;
}

std::vector<Phoneme> TTSEngine::GetPhonemes(const wchar_t* text, size_t length) {
    auto tokens = m_normalizer.Normalize(text, length);
    std::vector<ProsodyType> marks;
    return TokensToPhonemes(tokens, marks);
}

bool TTSEngine::Synthesize(const wchar_t* text, size_t length, AudioCallback callback) {
    m_stop_requested.store(false);

    // Stage 1: Text normalization
    auto tokens = m_normalizer.Normalize(text, length);
    if (tokens.empty()) return true;

    if (m_stop_requested.load()) return false;

    // Stage 2: Convert tokens to phonemes
    std::vector<ProsodyType> prosody_marks;
    auto phonemes = TokensToPhonemes(tokens, prosody_marks);
    if (phonemes.empty()) return true;

    if (m_stop_requested.load()) return false;

    // Stage 3: Apply prosody (duration, pitch)
    auto events = m_prosody.ApplyProsody(phonemes, prosody_marks);
    if (events.empty()) return true;

    if (m_stop_requested.load()) return false;

    // Stage 4: Apply coarticulation -> generate Klatt frames
    auto frames = ApplyCoarticulation(events);
    if (frames.empty()) return true;

    // Stage 5: Synthesize frames to PCM
    m_klatt.Init(SAMPLE_RATE);
    m_klatt.StartFadeIn();

    int16_t frame_buffer[SAMPLES_PER_FRAME];
    std::vector<int16_t> output_buffer;
    output_buffer.reserve(2048);

    for (size_t i = 0; i < frames.size(); i++) {
        if (m_stop_requested.load()) return false;

        const KlattFrame& cur = frames[i];
        const KlattFrame& nxt = (i + 1 < frames.size()) ? frames[i + 1] : frames[i];

        // Start fade-out on last frame to prevent click
        if (i == frames.size() - 1) {
            m_klatt.StartFadeOut();
        }

        int n = m_klatt.SynthesizeFrame(cur, nxt, frame_buffer, SAMPLES_PER_FRAME);

        // Apply volume
        if (m_volume < 0.99f) {
            for (int j = 0; j < n; j++) {
                frame_buffer[j] = static_cast<int16_t>(frame_buffer[j] * m_volume);
            }
        }

        output_buffer.insert(output_buffer.end(), frame_buffer, frame_buffer + n);

        // Flush buffer periodically (every ~2048 samples ~ 85ms at 24kHz)
        if (output_buffer.size() >= 2048) {
            if (callback) {
                if (!callback(output_buffer.data(), output_buffer.size(), 0)) {
                    return false; // callback requested stop
                }
            }
            output_buffer.clear();
        }
    }

    // Flush remaining samples
    if (!output_buffer.empty() && callback) {
        callback(output_buffer.data(), output_buffer.size(), 0);
    }

    return true;
}

std::vector<int16_t> TTSEngine::SynthesizeToBuffer(const wchar_t* text, size_t length) {
    std::vector<int16_t> result;

    Synthesize(text, length, [&result](const int16_t* samples, size_t count, size_t) -> bool {
        result.insert(result.end(), samples, samples + count);
        return true;
    });

    return result;
}

// WAV file writer
bool WriteWAV(const char* filename, const int16_t* samples, size_t count, int sample_rate) {
    FILE* f = fopen(filename, "wb");
    if (!f) return false;

    uint32_t data_size = static_cast<uint32_t>(count * sizeof(int16_t));
    uint32_t file_size = 36 + data_size;

    // RIFF header
    fwrite("RIFF", 1, 4, f);
    fwrite(&file_size, 4, 1, f);
    fwrite("WAVE", 1, 4, f);

    // fmt chunk
    fwrite("fmt ", 1, 4, f);
    uint32_t fmt_size = 16;
    uint16_t audio_format = 1; // PCM
    uint16_t num_channels = 1;
    uint32_t sr = static_cast<uint32_t>(sample_rate);
    uint16_t bits_per_sample = 16;
    uint16_t block_align = num_channels * bits_per_sample / 8;
    uint32_t byte_rate = sr * block_align;

    fwrite(&fmt_size, 4, 1, f);
    fwrite(&audio_format, 2, 1, f);
    fwrite(&num_channels, 2, 1, f);
    fwrite(&sr, 4, 1, f);
    fwrite(&byte_rate, 4, 1, f);
    fwrite(&block_align, 2, 1, f);
    fwrite(&bits_per_sample, 2, 1, f);

    // data chunk
    fwrite("data", 1, 4, f);
    fwrite(&data_size, 4, 1, f);
    fwrite(samples, sizeof(int16_t), count, f);

    fclose(f);
    return true;
}

} // namespace velovoice
