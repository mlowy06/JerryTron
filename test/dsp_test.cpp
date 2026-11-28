// Offline sanity test: plucked-string-like input through the DSP,
// checks for NaN/blowups and that the cutoff actually sweeps.
#include "../Source/JerryTronDSP.h"
#include <cstdio>
#include <cmath>
#include <vector>

int main()
{
    using namespace jerrytron;
    const double sr = 48000.0;
    const int n = (int) (sr * 2.0);

    for (int m = 0; m < 3; ++m)
    for (float peak : { 0.0f, 0.6f, 1.0f })
    for (bool hi : { false, true })
    {
        EnvelopeFollower env; env.prepare (sr);
        SVF f;
        float maxOut = 0, minFc = 1e9f, maxFc = 0;
        bool bad = false;
        for (int i = 0; i < n; ++i)
        {
            double t = std::fmod (i / sr, 0.5);           // re-pluck every 0.5 s
            float x = 0.8f * (float) (std::exp (-t * 6.0) *
                      (std::sin (2 * M_PI * 196 * t) + 0.5 * std::sin (2 * M_PI * 392 * t)));
            float e  = env.process (x);
            float c  = Mapper::controlFromEnvelope (e, 0.5f);
            float fc = std::min (Mapper::cutoffHz (c, hi, true), (float) (0.45 * sr));
            float q  = Mapper::q (peak);
            float y  = f.process (x, std::tan ((float) M_PI * fc / (float) sr), 1.0f / q, (Mode) m) * Mapper::levelComp (q, (Mode) m);
            if (! std::isfinite (y)) bad = true;
            maxOut = std::max (maxOut, std::fabs (y));
            minFc = std::min (minFc, fc); maxFc = std::max (maxFc, fc);
        }
        std::printf ("mode %d peak %.1f range %s | maxOut %.2f | fc %6.0f..%6.0f Hz %s\n",
                     m, peak, hi ? "Hi" : "Lo", maxOut, minFc, maxFc, bad ? "NAN!" : "ok");
    }
}
