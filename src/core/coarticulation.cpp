#include "coarticulation.h"
#include "formant_tables.h"
#include <cmath>
#include <algorithm>

namespace velovoice {

// Smoothstep interpolation: 3t^2 - 2t^3
static inline double smoothstep(double t) {
    t = std::max(0.0, std::min(1.0, t));
    return t * t * (3.0 - 2.0 * t);
}

// Interpolate between two formant parameter sets
static KlattFrame InterpolateFormants(const PhonemeFormants& from,
                                       const PhonemeFormants& to,
                                       double t, double f0) {
    KlattFrame frame;
    memset(&frame, 0, sizeof(frame));

    double s = smoothstep(t);
    double inv_s = 1.0 - s;

    frame.F0 = static_cast<int16_t>(f0 * 10.0);
    frame.F1 = static_cast<int16_t>(from.F1 * inv_s + to.F1 * s);
    frame.F2 = static_cast<int16_t>(from.F2 * inv_s + to.F2 * s);
    frame.F3 = static_cast<int16_t>(from.F3 * inv_s + to.F3 * s);
    frame.F4 = static_cast<int16_t>(from.F4 * inv_s + to.F4 * s);
    frame.F5 = static_cast<int16_t>(from.F5 * inv_s + to.F5 * s);
    frame.F6 = 4500;

    frame.B1 = static_cast<int16_t>(from.B1 * inv_s + to.B1 * s);
    frame.B2 = static_cast<int16_t>(from.B2 * inv_s + to.B2 * s);
    frame.B3 = static_cast<int16_t>(from.B3 * inv_s + to.B3 * s);
    frame.B4 = static_cast<int16_t>(from.B4 * inv_s + to.B4 * s);
    frame.B5 = static_cast<int16_t>(from.B5 * inv_s + to.B5 * s);
    frame.B6 = 200;

    frame.AV = static_cast<int16_t>(from.AV * inv_s + to.AV * s);
    frame.AH = static_cast<int16_t>(from.AH * inv_s + to.AH * s);
    frame.AF = static_cast<int16_t>(from.AF * inv_s + to.AF * s);

    frame.A1 = static_cast<int16_t>(from.A1 * inv_s + to.A1 * s);
    frame.A2 = static_cast<int16_t>(from.A2 * inv_s + to.A2 * s);
    frame.A3 = static_cast<int16_t>(from.A3 * inv_s + to.A3 * s);
    frame.A4 = static_cast<int16_t>(from.A4 * inv_s + to.A4 * s);
    frame.A5 = static_cast<int16_t>(from.A5 * inv_s + to.A5 * s);
    frame.AN = static_cast<int16_t>(from.AN * inv_s + to.AN * s);
    frame.AB = 0;

    frame.FNP = static_cast<int16_t>(from.FNP * inv_s + to.FNP * s);
    frame.FNZ = static_cast<int16_t>(from.FNZ * inv_s + to.FNZ * s);
    frame.BNP = static_cast<int16_t>(from.BNP * inv_s + to.BNP * s);
    frame.BNZ = static_cast<int16_t>(from.BNZ * inv_s + to.BNZ * s);

    frame.TLTdb = static_cast<int16_t>(from.TLTdb * inv_s + to.TLTdb * s);
    frame.Kopen = static_cast<int16_t>(from.Kopen * inv_s + to.Kopen * s);

    // Use the synthesis model of whichever phoneme has more weight
    frame.synth_model = (s < 0.5) ? from.synth_model : to.synth_model;

    return frame;
}

std::vector<KlattFrame> ApplyCoarticulation(const std::vector<PhonemeEvent>& phonemes) {
    std::vector<KlattFrame> frames;
    if (phonemes.empty()) return frames;

    double frame_dur_ms = FRAME_DURATION_MS;

    for (size_t pi = 0; pi < phonemes.size(); pi++) {
        const PhonemeEvent& pe = phonemes[pi];
        const PhonemeFormants& cur_formants = GetFormants(pe.phoneme);

        // Get neighbor formants for transitions
        const PhonemeFormants& prev_formants = (pi > 0) ?
            GetFormants(phonemes[pi - 1].phoneme) : cur_formants;
        const PhonemeFormants& next_formants = (pi + 1 < phonemes.size()) ?
            GetFormants(phonemes[pi + 1].phoneme) : cur_formants;

        // Number of frames for this phoneme
        int num_frames = std::max(1, static_cast<int>(pe.duration_ms / frame_dur_ms + 0.5));

        // Transition fractions: how much of phoneme is transition
        double onset_frac = 0.3;   // first 30% is transition from previous
        double offset_frac = 0.3;  // last 30% is transition to next

        // For very short phonemes, reduce transitions
        if (num_frames <= 2) {
            onset_frac = 0.5;
            offset_frac = 0.5;
        }

        // Silence/pause: no transitions
        if (IsSilence(pe.phoneme)) {
            onset_frac = 0.0;
            offset_frac = 0.0;
        }

        for (int fi = 0; fi < num_frames; fi++) {
            double pos = static_cast<double>(fi) / static_cast<double>(num_frames);

            // Interpolate F0 across the phoneme
            double f0 = pe.f0_start_hz + (pe.f0_end_hz - pe.f0_start_hz) * pos;
            f0 /= 10.0; // convert from 0.1Hz units to Hz

            KlattFrame frame;

            if (pos < onset_frac && pi > 0) {
                // Onset transition: blend from previous phoneme to current
                double t_onset = pos / onset_frac;
                frame = InterpolateFormants(prev_formants, cur_formants, t_onset, f0);
            } else if (pos > (1.0 - offset_frac) && pi + 1 < phonemes.size()) {
                // Offset transition: blend from current to next phoneme
                double t_offset = (pos - (1.0 - offset_frac)) / offset_frac;
                frame = InterpolateFormants(cur_formants, next_formants, t_offset, f0);
            } else {
                // Steady state: use current phoneme's formants
                frame = InterpolateFormants(cur_formants, cur_formants, 0.0, f0);
            }

            frames.push_back(frame);
        }
    }

    return frames;
}

} // namespace velovoice
