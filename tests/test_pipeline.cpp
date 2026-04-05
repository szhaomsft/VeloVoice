// Basic end-to-end pipeline test
// Verifies that text produces non-empty PCM output

#include "core/tts_engine.h"
#include "core/klatt_params.h"
#include <cstdio>
#include <cassert>
#include <cmath>

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) printf("  TEST: %s ... ", #name);
#define PASS() do { printf("PASS\n"); tests_passed++; } while(0)
#define FAIL(msg) do { printf("FAIL: %s\n", msg); tests_failed++; } while(0)
#define CHECK(cond, msg) do { if (!(cond)) { FAIL(msg); return; } } while(0)

using namespace velovoice;

void test_basic_synthesis() {
    TEST(basic_synthesis);

    TTSEngine engine;
    auto pcm = engine.SynthesizeToBuffer(L"Hello", 5);
    CHECK(!pcm.empty(), "synthesis produced no audio");
    CHECK(pcm.size() > 100, "audio too short");

    // Check for non-silence (at least some samples should be non-zero)
    bool has_signal = false;
    for (size_t i = 0; i < pcm.size(); i++) {
        if (abs(pcm[i]) > 10) {
            has_signal = true;
            break;
        }
    }
    CHECK(has_signal, "audio is all silence");
    PASS();
}

void test_rate_scaling() {
    TEST(rate_scaling);

    TTSEngine engine;

    // At 1x
    engine.SetRate(1.0f);
    auto pcm_1x = engine.SynthesizeToBuffer(L"Hello world", 11);

    // At 4x
    engine.SetRate(4.0f);
    auto pcm_4x = engine.SynthesizeToBuffer(L"Hello world", 11);

    CHECK(!pcm_1x.empty(), "1x synthesis empty");
    CHECK(!pcm_4x.empty(), "4x synthesis empty");

    // 4x should be roughly 3-5x shorter (not exactly due to minimum durations)
    double ratio = static_cast<double>(pcm_1x.size()) / static_cast<double>(pcm_4x.size());
    CHECK(ratio > 2.0, "4x speed not fast enough");
    CHECK(ratio < 8.0, "4x speed too compressed");

    PASS();
}

void test_empty_input() {
    TEST(empty_input);

    TTSEngine engine;
    auto pcm = engine.SynthesizeToBuffer(L"", 0);
    CHECK(pcm.empty(), "empty input should produce no audio");
    PASS();
}

void test_number_expansion() {
    TEST(number_expansion);

    TTSEngine engine;
    auto pcm = engine.SynthesizeToBuffer(L"There are 42 items", 18);
    CHECK(!pcm.empty(), "number synthesis produced no audio");
    CHECK(pcm.size() > 200, "audio too short for sentence with number");
    PASS();
}

void test_phoneme_generation() {
    TEST(phoneme_generation);

    TTSEngine engine;
    auto phonemes = engine.GetPhonemes(L"hello", 5);
    CHECK(!phonemes.empty(), "no phonemes generated");
    CHECK(phonemes.size() >= 3, "too few phonemes for 'hello'");

    // Should contain at least HH and some vowel
    bool has_h = false;
    bool has_vowel = false;
    for (auto ph : phonemes) {
        if (ph == Phoneme::HH) has_h = true;
        if (IsVowel(ph)) has_vowel = true;
    }
    CHECK(has_h, "missing HH phoneme in 'hello'");
    CHECK(has_vowel, "missing vowel in 'hello'");
    PASS();
}

void test_wav_output() {
    TEST(wav_output);

    TTSEngine engine;
    auto pcm = engine.SynthesizeToBuffer(L"Test", 4);
    CHECK(!pcm.empty(), "synthesis failed");

    bool ok = WriteWAV("test_output.wav", pcm.data(), pcm.size(), SAMPLE_RATE);
    CHECK(ok, "WAV write failed");

    // Verify file exists and has reasonable size
    FILE* f = fopen("test_output.wav", "rb");
    CHECK(f != nullptr, "WAV file not found");
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fclose(f);
    CHECK(size > 44, "WAV file too small (header only)");

    // Clean up
    remove("test_output.wav");
    PASS();
}

void test_high_speed() {
    TEST(high_speed_8x);

    TTSEngine engine;
    engine.SetRate(8.0f);
    auto pcm = engine.SynthesizeToBuffer(L"The quick brown fox jumps over the lazy dog", 44);
    CHECK(!pcm.empty(), "8x synthesis produced no audio");

    // Should still have signal
    bool has_signal = false;
    for (size_t i = 0; i < pcm.size(); i++) {
        if (abs(pcm[i]) > 10) {
            has_signal = true;
            break;
        }
    }
    CHECK(has_signal, "8x audio is all silence");
    PASS();
}

int main() {
    printf("VeloVoiceTTS Pipeline Tests\n");
    printf("==========================\n\n");

    test_basic_synthesis();
    test_rate_scaling();
    test_empty_input();
    test_number_expansion();
    test_phoneme_generation();
    test_wav_output();
    test_high_speed();

    printf("\n==========================\n");
    printf("Results: %d passed, %d failed\n", tests_passed, tests_failed);

    return tests_failed > 0 ? 1 : 0;
}
