// Tekk Box Sound-Engine. Reines C++17 ohne JUCE, rechnet exakt wie tekklib.js im Browser.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace tekk {

constexpr double SR = 44100.0;
constexpr double PI = 3.141592653589793;

struct KickParams { double note, ps, pd, len, dec, shape, click, ctone, clen, drive; int type, stages; double cf, cdb, lp, lc, loud; };
struct Tone  { int w; double f0, f1, pd, hold, dec, lvl; };
struct Noise { int ft; double f, q, dec, lvl; int bursts; double spread; };
struct Metal { double f, hp, dec, lvl; };

struct Sound {
    std::string name, cat;
    bool isKick = false;
    KickParams kick {};
    int nTones = 0;
    Tone tones[3] {};
    bool hasNoise = false; Noise noise {};
    bool hasMetal = false; Metal metal {};
    double click = 0, drive = 0, hp = 20, lp = 16000, len = 0.4;
};

struct Rng {
    uint32_t a;
    explicit Rng (uint32_t seed) : a (seed) {}
    double next()
    {
        a += 0x6D2B79F5u;
        uint32_t t = (a ^ (a >> 15)) * (1u | a);
        t = (t + ((t ^ (t >> 7)) * (61u | t))) ^ t;
        return (double) (t ^ (t >> 14)) / 4294967296.0;
    }
};

struct Coefs { double b0, b1, b2, a1, a2; };

// type: 0 Peak, 1 Lowpass, 2 Highpass, 3 Bandpass
inline Coefs bq (int type, double f, double q, double db)
{
    const double w = 2 * PI * std::min (f, SR * 0.45) / SR, c = std::cos (w), s = std::sin (w), al = s / (2 * q), A = std::pow (10.0, db / 40);
    double b0, b1, b2, a0, a1, a2;
    if (type == 1)      { b0 = (1 - c) / 2; b1 = 1 - c; b2 = b0; a0 = 1 + al; a1 = -2 * c; a2 = 1 - al; }
    else if (type == 2) { b0 = (1 + c) / 2; b1 = -(1 + c); b2 = b0; a0 = 1 + al; a1 = -2 * c; a2 = 1 - al; }
    else if (type == 3) { b0 = al; b1 = 0; b2 = -al; a0 = 1 + al; a1 = -2 * c; a2 = 1 - al; }
    else                { b0 = 1 + al * A; b1 = -2 * c; b2 = 1 - al * A; a0 = 1 + al / A; a1 = -2 * c; a2 = 1 - al / A; }
    return { b0 / a0, b1 / a0, b2 / a0, a1 / a0, a2 / a0 };
}

inline void filt (std::vector<float>& x, const Coefs& k)
{
    double x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    for (auto& s : x)
    {
        const double v = s, y = k.b0 * v + k.b1 * x1 + k.b2 * x2 - k.a1 * y1 - k.a2 * y2;
        x2 = x1; x1 = v; y2 = y1; y1 = y; s = (float) y;
    }
}

inline double mtof (double m) { return 440.0 * std::pow (2.0, (m - 69) / 12); }

inline double shapeFn (int t, double v)
{
    if (t == 1) return v > 1 ? 1 : v < -1 ? -1 : v;
    if (t == 2) return std::sin (v);
    if (t == 3) return v > 0 ? std::tanh (v) : std::tanh (v * 0.55) * 1.25;
    return std::tanh (v);
}

// Hardtekk-Kick aus der Kick Schmiede
inline void renderKick (const KickParams& p, std::vector<float>& out)
{
    const size_t N = out.size();
    const double f0 = mtof (p.note);
    Rng r (1234);
    double ph = 0;
    const double dec = p.dec, pd = p.pd, sk = 1 + p.shape * 6, sn = std::tanh (sk), cl = p.clen, hpA = std::exp (-2 * PI * p.ctone / SR);
    double hy = 0, hx = 0;
    for (size_t i = 0; i < N; ++i)
    {
        const double t = (double) i / SR, f = f0 + (p.ps - f0) * std::exp (-t / pd);
        ph += 2 * PI * f / SR;
        const double env = t < 0.0005 ? t / 0.0005 : t < 0.008 ? 1 : std::exp (-(t - 0.008) / (dec * 2.2));
        const double n = r.next() * 2 - 1;
        hy = hpA * (hy + n - hx); hx = n;
        out[i] = (float) (std::tanh (std::sin (ph) * sk) / sn * env + hy * p.click * 1.6 * std::exp (-t / cl));
    }
    const double g = std::pow (p.drive, 1.0 / p.stages) * (p.stages > 1 ? 1.3 : 1);
    for (int s = 0; s < p.stages; ++s)
    {
        filt (out, bq (0, p.cf, 0.9, p.cdb / p.stages));
        filt (out, bq (2, 20, 0.7, 0));
        for (auto& v : out) v = (float) shapeFn (p.type, v * g);
    }
    for (size_t i = 0; i < N; ++i)
    {
        const double t = (double) i / SR;
        if (t > 0.02) out[i] = (float) (out[i] * std::exp (-(t - 0.02) / dec));
    }
    filt (out, bq (2, p.lc, 0.75, 0));
    filt (out, bq (1, p.lp, 0.707, 0));
    double pk = 0;
    for (auto v : out) pk = std::max (pk, (double) std::abs (v));
    const double lg = (1 + p.loud * 2.2) / (pk > 0 ? pk : 1);
    for (auto& v : out) { const double x = v * lg; v = (float) (x > 1 ? 1 : x < -1 ? -1 : x); }
}

inline double osc (int w, double ph)
{
    const double s = std::sin (ph);
    if (w == 1) return std::asin (s) * 2 / PI;
    if (w == 2) return std::tanh (s * 6);
    return s;
}

static const double METAL_RATIOS[6] = { 1, 304.4 / 205.3, 369.6 / 205.3, 522.7 / 205.3, 540 / 205.3, 800 / 205.3 };

// tune: Halbtöne, decMul: 0.25..4, drv: 0..1. Ergebnis: 44,1 kHz mono, Peak 0.89
inline std::vector<float> render (const Sound& S, double tune, double decMul, double drv)
{
    const double k = std::pow (2.0, tune / 12);
    std::vector<float> out;
    if (S.isKick)
    {
        KickParams p = S.kick;
        p.note += tune; p.dec *= decMul; p.len = std::min (1.5, p.len * decMul); p.drive *= 1 + drv * 2;
        out.assign ((size_t) std::floor (SR * p.len), 0.0f);
        renderKick (p, out);
    }
    else
    {
        const double len = std::min (4.0, S.len * decMul);
        const size_t N = (size_t) std::floor (SR * len);
        out.assign (N, 0.0f);
        std::vector<float> tmp (N, 0.0f);
        Rng r (4321);
        for (int ti = 0; ti < S.nTones; ++ti)
        {
            const Tone& T = S.tones[ti];
            double ph = 0;
            const double f0 = T.f0 * k, f1 = T.f1 * k, pd = T.pd, hold = T.hold, dec = T.dec * decMul, lv = T.lvl;
            for (size_t i = 0; i < N; ++i)
            {
                const double t = (double) i / SR, f = pd > 0 ? f1 + (f0 - f1) * std::exp (-t / pd) : f1;
                ph += 2 * PI * f / SR;
                const double a = t < 0.001 ? t / 0.001 : 1, e = t < hold ? 1 : std::exp (-(t - hold) / dec);
                out[i] = (float) ((double) out[i] + osc (T.w, ph) * a * e * lv);
            }
        }
        if (S.hasNoise)
        {
            const Noise& n = S.noise;
            const double dec = n.dec * decMul, sp = n.spread;
            const int b = n.bursts;
            for (size_t i = 0; i < N; ++i) tmp[i] = (float) (r.next() * 2 - 1);
            filt (tmp, bq (n.ft, n.f * k, n.q, 0));
            for (size_t i = 0; i < N; ++i)
            {
                const double t = (double) i / SR;
                double e;
                if (b > 0) e = t < b * sp ? std::exp (-std::fmod (t, sp) / 0.004) : std::exp (-(t - b * sp) / dec);
                else e = (t < 0.0005 ? t / 0.0005 : 1) * std::exp (-t / dec);
                out[i] = (float) ((double) out[i] + tmp[i] * e * n.lvl);
            }
        }
        if (S.hasMetal)
        {
            const Metal& m = S.metal;
            const double dec = m.dec * decMul;
            double ph[6] = { 0, 0, 0, 0, 0, 0 };
            for (size_t i = 0; i < N; ++i)
            {
                double v = 0;
                for (int j = 0; j < 6; ++j) { ph[j] += 2 * PI * m.f * k * METAL_RATIOS[j] / SR; v += std::sin (ph[j]) >= 0 ? 1 : -1; }
                tmp[i] = (float) (v / 6);
            }
            const double hf = m.hp * std::min (k, 1.5);
            filt (tmp, bq (2, hf, 0.7, 0));
            filt (tmp, bq (2, hf, 0.7, 0));
            for (size_t i = 0; i < N; ++i)
                out[i] = (float) ((double) out[i] + tmp[i] * m.lvl * std::exp (-((double) i / SR) / dec) * 2);
        }
        if (S.click > 0)
            for (size_t i = 0; i < N; ++i)
            {
                const double t = (double) i / SR;
                out[i] = (float) ((double) out[i] + (r.next() * 2 - 1) * S.click * std::exp (-t / 0.0015));
            }
        const double d = S.drive > 0 ? S.drive * (1 + drv * 3) : drv * 20;
        if (d > 0)
        {
            const double tn = std::tanh (d);
            for (auto& v : out) v = (float) (std::tanh (v * d) / tn);
        }
        filt (out, bq (2, S.hp, 0.707, 0));
        filt (out, bq (1, S.lp, 0.707, 0));
    }
    const size_t N = out.size();
    double pk = 0;
    for (auto v : out) pk = std::max (pk, (double) std::abs (v));
    const double g = 0.89 / (pk > 0 ? pk : 1);
    for (auto& v : out) v = (float) (v * g);
    const size_t fd = std::min (N, (size_t) std::floor (SR * 0.005));
    for (size_t i = 0; i < fd; ++i) out[N - 1 - i] = (float) (out[N - 1 - i] * (0.5 - 0.5 * std::cos (PI * (double) i / (double) fd)));
    return out;
}

} // namespace tekk
