#pragma once

#define _USE_MATH_DEFINES
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace velovoice {

// Second-order IIR resonator (bandpass filter)
// Matches espeak-ng coefficient calculation:
//   r = exp(-pi * bw / sr)
//   c = -(r * r)
//   b = r * 2 * cos(2*pi*f/sr)
//   a = 1 - b - c
struct Resonator {
    double a;   // input coefficient
    double b;   // first delay coefficient
    double c;   // second delay coefficient
    double p1;  // first delay element (previous output)
    double p2;  // second delay element

    void Reset() { p1 = 0.0; p2 = 0.0; }

    void SetFreqBW(double freq_hz, double bw_hz, double sample_rate) {
        // espeak-ng: setabc()
        double minus_pi_t = -M_PI / sample_rate;
        double two_pi_t = 2.0 * M_PI / sample_rate;

        double r = exp(minus_pi_t * bw_hz);

        c = -(r * r);
        b = r * cos(two_pi_t * freq_hz) * 2.0;
        a = 1.0 - b - c;
    }

    // Set as anti-resonator: inverted coefficients (a'=1/a, b'=-b/a, c'=-c/a)
    void SetAntiFreqBW(double freq_hz, double bw_hz, double sample_rate) {
        // espeak-ng: setzeroabc() - first compute as resonator with negated freq
        double minus_pi_t = -M_PI / sample_rate;
        double two_pi_t = 2.0 * M_PI / sample_rate;

        double r = exp(minus_pi_t * bw_hz);

        c = -(r * r);
        b = r * cos(two_pi_t * (-freq_hz)) * 2.0;
        a = 1.0 - b - c;

        // Convert to anti-resonator coefficients
        if (a != 0.0) {
            a = 1.0 / a;
            c *= -a;
            b *= -a;
        }
    }

    // Process one sample through the resonator
    inline double Tick(double input) {
        double output = a * input + b * p1 + c * p2;
        p2 = p1;
        p1 = output;
        return output;
    }

    // Antiresonator: stores input (not output) in delay line
    inline double AntiTick(double input) {
        double output = a * input + b * p1 + c * p2;
        p2 = p1;
        p1 = input;
        return output;
    }
};

// DC blocking filter: removes DC offset from signal
// H(z) = (1 - z^-1) / (1 - R*z^-1), where R is close to 1
struct DCBlocker {
    double x1;  // previous input
    double y1;  // previous output
    double R;   // pole radius (0.995-0.999)

    void Reset() { x1 = 0.0; y1 = 0.0; R = 0.998; }

    inline double Tick(double input) {
        double output = input - x1 + R * y1;
        x1 = input;
        y1 = output;
        return output;
    }
};

} // namespace velovoice
