// Quick diagnostic: dump sample statistics from the synthesis pipeline
#include "core/tts_engine.h"
#include "core/klatt_params.h"
#include "core/klatt.h"
#include "core/formant_tables.h"
#include "core/coarticulation.h"
#include "core/phoneme.h"
#include "core/resonator.h"
#include "core/glottal_source.h"
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <vector>

using namespace velovoice;

void dump_samples(const char* label, const int16_t* data, size_t count) {
    if (count == 0) { printf("  %s: EMPTY\n", label); return; }
    int16_t mn = data[0], mx = data[0];
    double sum = 0, sum_sq = 0;
    int nonzero = 0;
    for (size_t i = 0; i < count; i++) {
        if (data[i] < mn) mn = data[i];
        if (data[i] > mx) mx = data[i];
        sum += data[i];
        sum_sq += (double)data[i] * data[i];
        if (data[i] != 0) nonzero++;
    }
    double mean = sum / count;
    double rms = sqrt(sum_sq / count);
    printf("  %s: %zu samples, min=%d, max=%d, mean=%.2f, RMS=%.2f, nonzero=%d (%.1f%%)\n",
           label, count, mn, mx, mean, rms, nonzero, 100.0*nonzero/count);
    // Print first 20 samples
    printf("    first 20: ");
    for (int i = 0; i < 20 && i < (int)count; i++) printf("%d ", data[i]);
    printf("\n");
}

int main() {
    printf("=== DIAGNOSTIC: Checking synthesis signal chain ===\n\n");

    // Test 1: Raw glottal source
    printf("--- Test 1: Raw Glottal Source ---\n");
    {
        GlottalSource src;
        src.Init(static_cast<double>(SAMPLE_RATE));
        src.SetPitch(120.0);
        src.voicing_amp = 1.0;
        src.PitchSyncReset();

        std::vector<int16_t> samples(1000);
        double maxval = 0;
        for (int i = 0; i < 1000; i++) {
            double v = src.TickVoiced();
            if (fabs(v) > maxval) maxval = fabs(v);
            samples[i] = (int16_t)(v * 10000.0);
        }
        printf("  Raw glottal max amplitude (float): %.6f\n", maxval);
        dump_samples("Glottal (scaled x10000)", samples.data(), samples.size());
    }

    // Test 2: Single resonator with impulse
    printf("\n--- Test 2: Resonator with impulse ---\n");
    {
        Resonator r;
        r.Reset();
        r.SetFreqBW(500.0, 60.0, static_cast<double>(SAMPLE_RATE));
        printf("  Resonator coefficients: a=%.6f, b=%.6f, c=%.6f\n", r.a, r.b, r.c);

        std::vector<int16_t> samples(500);
        double maxval = 0;
        for (int i = 0; i < 500; i++) {
            double input = (i == 0) ? 1.0 : 0.0;
            double v = r.Tick(input);
            if (fabs(v) > maxval) maxval = fabs(v);
            samples[i] = (int16_t)(v * 30000.0);
        }
        printf("  Resonator max amplitude (float): %.6f\n", maxval);
        dump_samples("Resonator (scaled x30000)", samples.data(), samples.size());
    }

    // Test 3: Glottal source through a resonator chain
    printf("\n--- Test 3: Glottal -> Resonator chain ---\n");
    {
        GlottalSource src;
        src.Init(static_cast<double>(SAMPLE_RATE));
        src.SetPitch(120.0);
        src.voicing_amp = 1.0;
        src.PitchSyncReset();

        double sr = static_cast<double>(SAMPLE_RATE);
        Resonator f1, f2, f3;
        f1.Reset(); f1.SetFreqBW(730.0, 90.0, sr);
        f2.Reset(); f2.SetFreqBW(1090.0, 110.0, sr);
        f3.Reset(); f3.SetFreqBW(2440.0, 150.0, sr);

        std::vector<int16_t> samples(2000);
        double maxval = 0;
        for (int i = 0; i < 2000; i++) {
            double v = src.TickVoiced();
            v = f3.Tick(v);
            v = f2.Tick(v);
            v = f1.Tick(v);
            if (fabs(v) > maxval) maxval = fabs(v);
            samples[i] = (int16_t)(std::max(-32768.0, std::min(32767.0, v * 5000.0)));
        }
        printf("  Chain max amplitude (float): %.6f\n", maxval);
        dump_samples("Chain (scaled x5000)", samples.data(), samples.size());
    }

    // Test 4: KlattFrame synthesis
    printf("\n--- Test 4: Single Klatt Frame (vowel /aa/) ---\n");
    {
        KlattFrame frame;
        memset(&frame, 0, sizeof(frame));
        const PhonemeFormants& aa = GetFormants(Phoneme::AA);
        frame.F0 = 1200; // 120 Hz in 0.1Hz units
        frame.F1 = aa.F1; frame.F2 = aa.F2; frame.F3 = aa.F3;
        frame.F4 = aa.F4; frame.F5 = aa.F5; frame.F6 = 4500;
        frame.B1 = aa.B1; frame.B2 = aa.B2; frame.B3 = aa.B3;
        frame.B4 = aa.B4; frame.B5 = aa.B5; frame.B6 = 200;
        frame.AV = aa.AV; frame.AH = aa.AH; frame.AF = aa.AF;
        frame.A1 = aa.A1; frame.A2 = aa.A2; frame.A3 = aa.A3;
        frame.A4 = aa.A4; frame.A5 = aa.A5;
        frame.FNP = aa.FNP; frame.FNZ = aa.FNZ;
        frame.BNP = aa.BNP; frame.BNZ = aa.BNZ;
        frame.TLTdb = aa.TLTdb; frame.Kopen = aa.Kopen;
        frame.synth_model = aa.synth_model;

        printf("  Frame params: F0=%d F1=%d F2=%d F3=%d AV=%d AH=%d AF=%d model=%d\n",
               frame.F0, frame.F1, frame.F2, frame.F3, frame.AV, frame.AH, frame.AF, frame.synth_model);
        printf("  dBtoLinear(60) = %.8f\n", dBtoLinear(60));
        printf("  dBtoLinear(50) = %.8f\n", dBtoLinear(50));
        printf("  dBtoLinear(0) = %.8f\n", dBtoLinear(0));
        printf("  dBtoLinear(87) = %.8f\n", dBtoLinear(87));

        KlattState state;
        state.Init(SAMPLE_RATE);

        int16_t buf[SAMPLES_PER_FRAME];
        int n = state.SynthesizeFrame(frame, frame, buf, SAMPLES_PER_FRAME);
        dump_samples("Klatt frame 1", buf, n);

        // Second frame (resonators warmed up)
        n = state.SynthesizeFrame(frame, frame, buf, SAMPLES_PER_FRAME);
        dump_samples("Klatt frame 2", buf, n);

        // Third frame
        n = state.SynthesizeFrame(frame, frame, buf, SAMPLES_PER_FRAME);
        dump_samples("Klatt frame 3", buf, n);

        // Generate 20 more frames and check
        for (int f = 0; f < 20; f++) {
            n = state.SynthesizeFrame(frame, frame, buf, SAMPLES_PER_FRAME);
        }
        dump_samples("Klatt frame 23", buf, n);
    }

    // Test 5: Full pipeline
    printf("\n--- Test 5: Full pipeline 'ah' ---\n");
    {
        TTSEngine engine;
        auto pcm = engine.SynthesizeToBuffer(L"ah", 2);
        dump_samples("Full pipeline 'ah'", pcm.data(), pcm.size());
    }

    printf("\n=== DIAGNOSTIC COMPLETE ===\n");
    return 0;
}
