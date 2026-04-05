// VeloVoiceTTS - Command-line test tool
// Synthesizes text to a WAV file for testing

#include "core/tts_engine.h"
#include "core/klatt_params.h"
#include "util/log.h"
#include <cstdio>
#include <cstring>
#include <string>

int main(int argc, char* argv[]) {
    // Defaults
    const char* output_file = "output.wav";
    float rate = 1.0f;
    float pitch = 120.0f;
    std::wstring text = L"Hello world. This is the VeloVoice text to speech engine.";

    // Parse arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            output_file = argv[++i];
        } else if (strcmp(argv[i], "-r") == 0 && i + 1 < argc) {
            rate = static_cast<float>(atof(argv[++i]));
        } else if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            pitch = static_cast<float>(atof(argv[++i]));
        } else if (strcmp(argv[i], "-v") == 0) {
            velovoice::SetLogLevel(velovoice::LogLevel::DEBUG);
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("Usage: velovoice_test [options] [text]\n");
            printf("Options:\n");
            printf("  -o <file>   Output WAV file (default: output.wav)\n");
            printf("  -r <rate>   Speech rate multiplier 0.5-8.0 (default: 1.0)\n");
            printf("  -p <pitch>  Base pitch in Hz 50-500 (default: 120)\n");
            printf("  -v          Verbose (debug logging)\n");
            printf("  -h          Show this help\n");
            return 0;
        } else {
            // Remaining args are the text
            text.clear();
            for (int j = i; j < argc; j++) {
                if (!text.empty()) text += L' ';
                // Simple ASCII to wide conversion
                for (const char* p = argv[j]; *p; p++) {
                    text += static_cast<wchar_t>(static_cast<unsigned char>(*p));
                }
            }
            break;
        }
    }

    printf("VeloVoiceTTS Test Tool\n");
    printf("  Rate: %.1fx\n", rate);
    printf("  Pitch: %.0f Hz\n", pitch);
    printf("  Sample rate: %d Hz\n", velovoice::SAMPLE_RATE);
    printf("  Output: %s\n", output_file);

    // Create engine and configure
    velovoice::TTSEngine engine;
    engine.SetRate(rate);
    engine.SetPitch(pitch);

    // Show phoneme breakdown
    printf("\nPhonemes: ");
    auto phonemes = engine.GetPhonemes(text.c_str(), text.size());
    for (auto ph : phonemes) {
        const auto& info = velovoice::GetPhonemeInfo(ph);
        printf("%s ", info.arpabet);
    }
    printf("\n");

    // Synthesize
    printf("Synthesizing %zu characters...\n", text.size());

    auto pcm = engine.SynthesizeToBuffer(text.c_str(), text.size());

    if (pcm.empty()) {
        fprintf(stderr, "Error: synthesis produced no audio\n");
        return 1;
    }

    double duration_sec = static_cast<double>(pcm.size()) / velovoice::SAMPLE_RATE;
    printf("Generated %zu samples (%.2f seconds)\n", pcm.size(), duration_sec);

    // Write WAV
    if (velovoice::WriteWAV(output_file, pcm.data(), pcm.size(), velovoice::SAMPLE_RATE)) {
        printf("Written to %s\n", output_file);
    } else {
        fprintf(stderr, "Error: failed to write %s\n", output_file);
        return 1;
    }

    return 0;
}
