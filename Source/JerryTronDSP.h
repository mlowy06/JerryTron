// JerryTronDSP.h — Mu-Tron III style envelope filter DSP.
// Header-only, no JUCE dependency, so it can be tested on its own.
//
// Signal flow (mirrors the original pedal):
//   input -> envelope follower (rectifier + opto/LDR-style smoothing)
//         -> control voltage (Gain = sensitivity)
//         -> exponential cutoff sweep (Range Lo/Hi, Drive Up/Down)
//         -> state-variable filter (LP / BP / HP, Peak = resonance)
//            with soft saturation in the resonant path, which gives the
//            squelchy "quack" instead of a sterile digital whistle.
#pragma once
#include <algorithm>
#include <cmath>

namespace jerrytron
{

enum class Mode { LowPass = 0, BandPass = 1, HighPass = 2 };

struct Settings
{
    Mode  mode    = Mode::BandPass;
    float peak    = 0.6f;   // 0..1  -> resonance (Q ~0.7 .. 12)
    float gain    = 0.5f;   // 0..1  -> envelope sensitivity (0 .. +40 dB)
    bool  rangeHi = false;  // Lo / Hi sweep range
    bool  driveUp = true;   // Up = harder picking opens filter, Down = closes it
};

// Two-stage follower. Stage 1 is a fast peak detector; stage 2 models the
// LED/LDR (Vactrol) in the original: quick to light up, slower to go dark,
// and slower still when it's nearly dark. That "lag" on release is a big part
// of the Mu-Tron's vocal, liquid sweep.
class EnvelopeFollower
{
public:
    void prepare (double sampleRate)
    {
        sr = sampleRate;
        detAttack  = coef (1.0);
        detRelease = coef (25.0);
        ldrAttack  = coef (3.0);
        ldrRelFast = coef (70.0);
        ldrRelSlow = coef (220.0);
        reset();
    }

    void reset() { det = 0.0f; ldr = 0.0f; }


    float process (float x)
    {
        const float r = std::fabs (x);
        det = r + (r > det ? detAttack : detRelease) * (det - r);

        float c;
        if (det > ldr)
            c = ldrAttack;
        else
        {
            // darker LDR -> slower release (blend between fast and slow)
            const float t = std::clamp (ldr * 4.0f, 0.0f, 1.0f);
            c = ldrRelSlow + t * (ldrRelFast - ldrRelSlow);
        }
        ldr = det + c * (ldr - det);
        return ldr;
    }

private:
    float coef (double ms) const { return (float) std::exp (-1.0 / (0.001 * ms * sr)); }

    double sr = 44100.0;
    float det = 0.0f, ldr = 0.0f;
    float detAttack = 0, detRelease = 0, ldrAttack = 0, ldrRelFast = 0, ldrRelSlow = 0;
};

// Topology-preserving-transform SVF (Zavalishin / Cytomic form) with a soft
// clipper on the band-pass integrator state. Stable under fast modulation.
class SVF
{
public:
    void reset() { ic1 = ic2 = 0.0f; }

    float process (float v0, float g, float k, Mode mode)
    {
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;

        const float v3 = v0 - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;

        ic1 = sat (2.0f * v1 - ic1);
        ic2 = 2.0f * v2 - ic2;

        switch (mode)
        {
            case Mode::LowPass:  return v2;
            case Mode::BandPass: return v1;
            case Mode::HighPass: return v0 - k * v1 - v2;
        }
        return v1;
    }

private:
    // Smooth limiter: linear for small signals, gently caps the resonance.
    static float sat (float x)
    {
        constexpr float h = 3.0f;
        return h * std::tanh (x / h);
    }

    float ic1 = 0.0f, ic2 = 0.0f;
};

// Slews the 0..1 control signal. The rise time is the audible "wah" on each
// pick: too fast and it's a click, slower and you hear the filter open.
class ControlSmoother
{
public:
    void prepare (double sampleRate) { sr = sampleRate; setAttackMs (25.0); fall = coef (8.0); value = 0.0f; }
    void setAttackMs (double ms) { rise = coef (ms); }
    float process (float target)
    {
        value = target + (target > value ? rise : fall) * (value - target);
        return value;
    }
private:
    float coef (double ms) const { return (float) std::exp (-1.0 / (0.001 * ms * sr)); }
    double sr = 44100.0;
    float rise = 0, fall = 0, value = 0;
};

// Maps settings + envelope to filter coefficients.
struct Mapper
{
    // Works in dB so the filter tracks a note's whole decay as a smooth,
    // even sweep instead of pinning at the top and then snapping shut.
    // gain 0..1: how quietly you can play and still reach the top of the sweep.
    static float controlFromEnvelope (float env, float gain)
    {
        const float envDb = 20.0f * std::log10 (env + 1.0e-6f);
        const float topDb = -3.0f - gain * 20.0f;   // level that fully opens the filter
        const float spanDb = 36.0f;                  // dynamic range mapped onto the sweep
        float c = std::clamp ((envDb - (topDb - spanDb)) / spanDb, 0.0f, 1.0f);
        return c * c * (3.0f - 2.0f * c);            // smooth ends, no hard corners
    }

    // sweepOctaves: width of the sweep (2..6). Range Lo/Hi shifts the bottom.
    static float cutoffHz (float control, bool rangeHi, bool driveUp, float sweepOctaves = 4.5f)
    {
        const float fLo = rangeHi ? 220.0f : 100.0f;
        const float c = driveUp ? control : 1.0f - control;
        return fLo * std::exp2 (sweepOctaves * c);
    }

    static float levelComp (float q, Mode mode)
    {
        const float makeup = (mode == Mode::BandPass) ? 2.0f : 1.0f;
        return makeup / std::sqrt (std::sqrt (q));
    }

    static float q (float peak) { return 0.7f * std::pow (12.0f / 0.7f, std::clamp (peak, 0.0f, 1.0f)); }
};

} // namespace jerrytron
