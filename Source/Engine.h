#pragma once
// Pikkufm: kolmen operaattorin FM/PM/PD-syntikka (ei JUCEa).
//
// Operaattorit 1–3 (8 aaltomuotoa, oma ADSR, karkea+hieno suhde tai kiinteä taajuus,
// op3:lla feedback). 6 algoritmia. Modulaatiotyyppi: PM (DX-tyyli, pysyy vireessä),
// TZ (lineaarinen läpi nollan), LIN (lineaarinen, taajuus ei mene negatiiviseksi),
// EXP (eksponentiaalinen: vire ajelehtii kuten analogisessa). Kantaja (op1) voi olla
// myös PD-aalto (Casio CZ -henkinen vaiheen vääristys), jonka syvyys seuraa op2:n verhoa.
// Makrot: Kirkkaus (kaikki indeksit), Isku (modulaattorien verhot), Velocity→kirkkaus,
// Pehmeys. LFO (vibrato/indeksi), arpeggiaattori, mono/liuku. Äänet 2x ylinäytteistettyinä.
// Perässä kirjaston suodin (Katkarapu/Kumiankka), särö (kfx::Dist) ja jousikaiku.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
#include "Fx.h"
#include "KhFilters.h"
#include "WestCoast.h"

namespace pf
{
constexpr double kPi = 3.14159265358979323846;
enum FmType { fmPM = 0, fmTZ, fmLin, fmExp };
enum Carrier { cSine = 0, cPdSaw, cPdSquare, cPdPulse, cPdReso };
enum Filt { filtOff = 0, filtKatkarapu, filtKumiankka };
enum ArpMode { arpUp = 0, arpDown, arpUpDown, arpRandom, arpPlayed };
constexpr int kAlgs = 6;
constexpr int kWaves = 8;

// algoritmit: mod[j] = bittimaski operaattoreista, jotka moduloivat op j:tä; out = kantajat
struct Alg { uint8_t mod[3]; uint8_t out; };
inline const Alg& algorithm (int a)
{
    // bitit: 1 = op1, 2 = op2, 4 = op3
    static const Alg A[kAlgs] = {
        { { 2, 4, 0 }, 1 },   // 1: 3→2→1
        { { 6, 0, 0 }, 1 },   // 2: (2+3)→1
        { { 4, 4, 0 }, 3 },   // 3: 3→1 ja 3→2, ulos 1+2
        { { 2, 0, 0 }, 5 },   // 4: 2→1, ulos 1+3
        { { 2, 4, 0 }, 3 },   // 5: 3→2→1, ulos 1+2
        { { 0, 0, 0 }, 7 },   // 6: kaikki rinnakkain (additiivinen)
    };
    return A[std::clamp (a, 0, kAlgs - 1)];
}

inline double coarseRatio (int c) { return c <= 0 ? 0.5 : (double) c; }

// aaltomuodot vaiheesta 0..1
inline double wave (int w, double ph)
{
    ph -= std::floor (ph);
    switch (w)
    {
        default:
        case 0: return kfx::sinPh (ph);                                              // Sini
        case 1: return ph < 0.5 ? kfx::sinPh (ph) : 0.0;                             // Puolisini
        case 2: return std::abs (kfx::sinPh (ph)) * 2.0 - 1.27;                      // Tasasuunnattu (DC pois)
        case 3: return (ph < 0.25 || (ph >= 0.5 && ph < 0.75)) ? kfx::sinPh (ph) : 0.0; // Neljännekset
        case 4: return ph < 0.5 ? kfx::sinPh (2.0 * ph) : 0.0;                       // Tupla
        case 5: return ph < 0.5 ? std::abs (kfx::sinPh (2.0 * ph)) * 2.0 - 0.64 : -0.64; // Tupla-tasasuunnattu
        case 6: { const double s = kfx::sinPh (ph); return s * std::abs (s); }       // Pehmeä (pyöreämpi)
        case 7: { const double s = kfx::sinPh (ph); return s * s * s * 1.2; }        // Kärki (terävä huippu)
    }
}

// PD (vaiheen vääristys): d = 0..1 syvyys
inline double pdWave (int mode, double ph, double d)
{
    ph -= std::floor (ph);
    d = std::clamp (d, 0.0, 0.98);
    switch (mode)
    {
        case cPdSaw:
        {
            const double k = 0.5 - 0.49 * d;               // taitekohta
            const double w = ph < k ? ph * 0.5 / k : 0.5 + (ph - k) * 0.5 / (1.0 - k);
            return -kfx::sinPh (w + 0.25);                 // -cos
        }
        case cPdSquare:
        {
            const double k = 0.25 - 0.24 * d;
            double h = ph < 0.5 ? ph : ph - 0.5;
            h = h < k ? h * 0.25 / k : (h < 0.5 - k ? 0.25 : 0.25 + (h - (0.5 - k)) * 0.25 / k);
            return -kfx::sinPh ((ph < 0.5 ? h : h + 0.5) + 0.25);
        }
        case cPdPulse:
        {
            // kosini puristetaan alkuun, loppu pysyy paikallaan: kapea pulssi
            const double k = 1.0 - 0.9 * d;
            return -kfx::sinPh (std::min (1.0, ph / k) + 0.25);
        }
        case cPdReso:
        {
            // resonanssi: nopeampi sini sahamaisen ikkunan sisällä
            const double r = 1.0 + 14.0 * d;
            return kfx::sinPh (ph * r) * (1.0 - ph) * 1.4 - 0.0;
        }
        default: return kfx::sinPh (ph);
    }
}

struct OpParams
{
    int coarse = 1;          // 0 = 0.5, 1..16
    float fine = 0.0f;       // 0..1 -> suhde * (1 + fine)
    bool fixed = false;
    float fixedHz = 440.0f;
    float level = 0.8f;
    int wave = 0;
    float a = 0.002f, d = 0.5f, s = 0.8f, r = 0.3f;
};

struct Params
{
    int alg = 0;
    int fmType = fmPM;
    int carrier = cSine;
    float pdDepth = 0.5f, pdEnv = 0.5f;
    OpParams op[3];
    float feedback = 0.0f;
    // makrot
    float bright = 1.0f;     // 0..2
    float punch = 0.0f;      // -1..1 (modulaattorien verhojen ajat × 2^(-2*isku))
    float velBright = 0.5f;
    float soft = 0.0f;
    // lfo
    float lfoRate = 5.0f; int lfoShape = 0; float lfoDelay = 0.3f, lfoPitch = 0.0f, lfoIndex = 0.0f;
    // arp
    bool arpOn = false; int arpMode = arpUp; int arpRate = 3; int arpOct = 1; float arpGate = 0.5f;
    // suodin & särö
    int filt = filtOff; float cutoff = 8000.0f, reso = 0.2f;
    int distType = 0; float dist = 0.4f, distMix = 0.0f;
    // ääni
    bool mono = false; float glide = 0.0f; float tune = 0.0f; float spring = 0.1f; float volumeDb = 0.0f;
};

inline double arpQuarters (int i)
{
    static const double q[] = { 1.0, 0.5, 1.0 / 3.0, 0.25, 1.0 / 6.0, 0.125 }; // 1/4 1/8 1/8T 1/16 1/16T 1/32
    return q[std::clamp (i, 0, 5)];
}

struct Rng
{
    uint32_t s = 0x2545F491u;
    double uni() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (double) (s >> 8) * (1.0 / 16777216.0); }
};

class Engine
{
public:
    static constexpr int kVoices = 8;

    void prepare (double sampleRate)
    {
        fs = sampleRate; fs2 = 2.0 * fs;
        for (auto& v : voices) v = Voice {};
        dec.reset();
        kat.prepare (fs); kat.setFlatHighs (true); kum.prepare (fs);
        dist.prepare (fs);
        spring.prepare (fs);
        held.clear(); held.reserve (128); order.clear(); order.reserve (128);
        lfoPh = 0; lfoSh = 0; softZ = 0;
        arpStepIdx = -1; arpPos = -1; arpNote = -1; arpOffAt = -1; freePpq = 0;
    }
    void setParams (const Params& np) { p = np; }
    void setTransport (double bpm_, double ppq_, bool playing_)
    {
        bpm = bpm_ > 1 ? bpm_ : 120.0;
        playing = playing_;
        if (playing) hostPpq = ppq_;
    }

    // --- MIDI sisään ---
    void noteOn (int note, float vel)
    {
        held.erase (std::remove (held.begin(), held.end(), note), held.end());
        held.push_back (note);
        order.erase (std::remove (order.begin(), order.end(), note), order.end());
        order.push_back (note);
        lastVel = vel;
        if (p.arpOn) return;
        voiceOn (note, vel);
    }
    void noteOff (int note)
    {
        held.erase (std::remove (held.begin(), held.end(), note), held.end());
        order.erase (std::remove (order.begin(), order.end(), note), order.end());
        if (p.arpOn) return;
        voiceOff (note);
    }
    void allNotesOff (bool hard)
    {
        held.clear(); order.clear();
        for (auto& v : voices) { v.gate = false; for (auto& e : v.env) e.stage = e.stage ? 4 : 0; if (hard) v.active = false; }
        arpNote = -1;
    }

    void render (float* L, float* R, int n)
    {
        prepareBlock();
        const double vol = std::pow (10.0, p.volumeDb / 20.0) * 0.36;
        const double softA = 1.0 - std::exp (-2.0 * kPi * std::min (0.45 * fs, 20000.0 * std::pow (2.0, -4.6 * p.soft)) / fs);
        const double qn = arpQuarters (p.arpRate);
        const double dPpq = bpm / 60.0 / fs;
        for (int i = 0; i < n; ++i)
        {
            // arpeggiaattori (näytteen tarkkuudella)
            const double ppq = playing ? hostPpq : freePpq;
            if (p.arpOn) arpTick (ppq, qn);
            else if (arpNote >= 0) { voiceOff (arpNote); arpNote = -1; }
            hostPpq += dPpq; freePpq += dPpq;

            // LFO
            lfoPh += p.lfoRate / fs;
            if (lfoPh >= 1.0) { lfoPh -= 1.0; lfoSh = rng.uni() * 2.0 - 1.0; }
            double lfo;
            switch (p.lfoShape)
            {
                case 1: lfo = 1.0 - 4.0 * std::abs (lfoPh - 0.5); break;
                case 2: lfo = lfoPh < 0.5 ? 1.0 : -1.0; break;
                case 3: lfo = lfoSh; break;
                default: lfo = kfx::sinPh (lfoPh); break;
            }

            double a = 0, b = 0;
            for (auto& v : voices)
            {
                if (! v.active) continue;
                double x0, x1;
                voiceTick (v, lfo, x0, x1);
                a += x0; b += x1;
            }
            double y = dec.down (a, b);
            softZ += softA * (y - softZ);
            y = softZ;
            if (p.filt == filtKatkarapu) y = kat.process ((float) y).lp;
            else if (p.filt == filtKumiankka) y = kum.process ((float) y);
            y = dist.process ((float) y);
            float l = (float) (y * vol), r = l;
            spring.process (l, r, p.spring * 0.9f);
            L[i] = l; R[i] = r;
        }
    }

    int activeVoices() const { int c = 0; for (auto& v : voices) c += v.active; return c; }

private:
    struct Env
    {
        int stage = 0;   // 1 A, 2 D, 3 S, 4 R
        double v = 0;
        double tick (double kA, double kD, double s, double kR, bool gate)
        {
            switch (stage)
            {
                case 1: v += (1.3 - v) * kA; if (v >= 1.0) { v = 1.0; stage = 2; } if (! gate) stage = 4; break;
                case 2: v += (s - v) * kD; if (! gate) stage = 4; break;
                case 4: v -= v * kR; if (v < 1e-5) { v = 0; stage = 0; } break;
                default: break;
            }
            return v;
        }
    };
    struct Voice
    {
        bool active = false, gate = false;
        int note = 60;
        float vel = 1;
        uint64_t age = 0;
        double pitch = 60, target = 60;
        double ph[3] {};
        double fb1 = 0, fb2 = 0;
        Env env[3];
        double tOn = 0;   // LFO-viive
    };

    Params p;
    double fs = 48000, fs2 = 96000;
    std::array<Voice, kVoices> voices {};
    uint64_t age = 0;
    kfx::Decim2 dec;
    kh::KatkarapuFilter kat;
    kh::KumiankkaFilter kum;
    kfx::Dist dist;
    kfx::Spring spring;
    Rng rng;
    double lfoPh = 0, lfoSh = 0, softZ = 0;
    // arpeggiaattori
    std::vector<int> held, order;
    float lastVel = 0.8f;
    double bpm = 120, hostPpq = 0, freePpq = 0;
    bool playing = false;
    long long arpStepIdx = -1;
    int arpPos = -1, arpNote = -1, arpDir = 1;
    double arpOffAt = -1;
    // lohkokohtaiset
    double kA[3] {}, kD[3] {}, kR[3] {};
    bool isCarrier[3] {};
    int nCarriers = 1;

    void prepareBlock()
    {
        const Alg& A = algorithm (p.alg);
        nCarriers = 0;
        for (int j = 0; j < 3; ++j) { isCarrier[j] = (A.out >> j) & 1; nCarriers += isCarrier[j]; }
        const double punchMul = std::pow (2.0, -2.0 * p.punch);
        for (int j = 0; j < 3; ++j)
        {
            const auto& o = p.op[j];
            const double m = isCarrier[j] ? 1.0 : punchMul;
            // Isku −: myös kantajien attack hidastuu (turpoava alku), Isku +: modulaattorien attack nopeutuu
            double att = (double) o.a * (isCarrier[j] ? 1.0 : std::min (1.0, punchMul));
            if (p.punch < 0.0f) att = std::max (att * punchMul, 0.2 * (double) -p.punch);
            kA[j] = 1.0 - std::exp (-1.0 / (std::max (0.0005, att) * fs2 * 0.3));
            kD[j] = 1.0 - std::exp (-1.0 / (std::max (0.003, (double) o.d * m) * fs2 * 0.25));
            kR[j] = 1.0 - std::exp (-1.0 / (std::max (0.003, (double) o.r) * fs2 * 0.25));
        }
        kat.set (p.cutoff, p.reso, 0.2);
        kum.set (p.cutoff, p.reso, 0.2);
        dist.set (p.dist, 0.6, p.distMix, p.distType, 700.0, 0.0);
    }

    void voiceOn (int note, float vel)
    {
        ++age;
        Voice* v = nullptr;
        bool legato = false;
        if (p.mono)
        {
            v = &voices[0];
            legato = v->active && v->gate && ! p.arpOn;
        }
        else
        {
            for (auto& x : voices) if (! x.active) { v = &x; break; }
            if (! v) { v = &voices[0]; for (auto& x : voices) if (x.age < v->age) v = &x; }
        }
        v->note = note; v->vel = vel; v->age = age; v->gate = true; v->target = note;
        if (! v->active || ! p.mono || p.glide < 0.0005f) v->pitch = note;
        if (! v->active) { v->ph[0] = v->ph[1] = v->ph[2] = 0; v->fb1 = v->fb2 = 0; }
        if (! legato) { for (auto& e : v->env) e.stage = 1; v->tOn = 0; }
        v->active = true;
    }
    void voiceOff (int note)
    {
        if (p.mono)
        {
            Voice& v = voices[0];
            if (! p.arpOn && ! held.empty()) { voiceOn (held.back(), v.vel); return; } // palaa edelliseen
            if (v.note == note) v.gate = false;
            return;
        }
        for (auto& v : voices) if (v.active && v.gate && v.note == note) v.gate = false;
    }

    void arpTick (double ppq, double qn)
    {
        if (arpNote >= 0 && arpOffAt >= 0 && ppq >= arpOffAt) { voiceOff (arpNote); arpNote = -1; arpOffAt = -1; }
        const long long step = (long long) std::floor (ppq / qn + 1e-9);
        if (step == arpStepIdx) return;
        arpStepIdx = step;
        if (held.empty()) { arpPos = -1; return; }
        // nuottilista: järjestetty tai soittojärjestys, oktaavit perään
        int list[128]; int n = 0;
        std::vector<int>& src = (p.arpMode == arpPlayed) ? order : held;
        int base[64]; int nb = 0;
        for (int x : src) if (nb < 64) base[nb++] = x;
        if (p.arpMode != arpPlayed) std::sort (base, base + nb);
        for (int o = 0; o < std::clamp (p.arpOct, 1, 3); ++o)
            for (int i = 0; i < nb && n < 128; ++i) list[n++] = base[i] + 12 * o;
        if (n == 0) return;
        switch (p.arpMode)
        {
            case arpDown: arpPos = arpPos <= 0 ? n - 1 : arpPos - 1; break;
            case arpUpDown:
                if (n == 1) { arpPos = 0; break; }
                arpPos += arpDir;
                if (arpPos >= n) { arpPos = n - 2; arpDir = -1; }
                if (arpPos < 0) { arpPos = 1; arpDir = 1; }
                break;
            case arpRandom: arpPos = (int) (rng.uni() * n) % n; break;
            default: arpPos = (arpPos + 1) % n; break;
        }
        arpPos = std::clamp (arpPos, 0, n - 1);
        if (arpNote >= 0) voiceOff (arpNote);
        arpNote = list[arpPos];
        voiceOn (arpNote, lastVel);
        arpOffAt = (step + std::clamp ((double) p.arpGate, 0.05, 1.0)) * qn - 1e-6;
    }

    // yksi näyte peruskellossa = kaksi 2x-näytettä
    void voiceTick (Voice& v, double lfo, double& out0, double& out1)
    {
        if (p.mono && p.glide > 0.0005f) v.pitch += (v.target - v.pitch) * (1.0 - std::exp (-1.0 / (p.glide * fs)));
        else v.pitch = v.target;
        v.tOn += 1.0 / fs;
        const double lfoFade = std::clamp (v.tOn / std::max (0.001, (double) p.lfoDelay), 0.0, 1.0);
        const double note = v.pitch + p.tune + p.lfoPitch * lfo * lfoFade;
        const double f0 = 440.0 * std::pow (2.0, (note - 69.0) / 12.0);
        double f[3];
        for (int j = 0; j < 3; ++j)
        {
            const auto& o = p.op[j];
            f[j] = o.fixed ? (double) o.fixedHz : f0 * coarseRatio (o.coarse) * (1.0 + o.fine);
        }
        const Alg& A = algorithm (p.alg);
        const double velMod = 1.0 - p.velBright + p.velBright * v.vel;
        // Isku +: modulaatioindeksi hyppää alussa ylös ja palaa ~40 ms:ssa (napakka, kirkas isku)
        const double punchT = p.punch > 0.0f ? 1.0 + 3.0 * p.punch * std::exp (-v.tOn / 0.04) : 1.0;
        const double idxMul = p.bright * velMod * (1.0 - 0.5 * p.soft) * punchT * (1.0 + p.lfoIndex * lfo * lfoFade);
        // Kirkkaus vaikuttaa myös kantajiin, joiden suhde on yli 1 (additiiviset algoritmit) ja takaisinkytkentään
        double carTilt[3] = { 1.0, 1.0, 1.0 };
        if (p.bright != 1.0f)
            for (int j = 0; j < 3; ++j)
            {
                const double r = f[j] / f0;
                if (isCarrier[j] && r > 1.01) carTilt[j] = std::pow (std::max (0.02, (double) p.bright), 0.8 * std::log2 (r));
            }
        const double velCar = 0.3 + 0.7 * v.vel;
        bool any = false;

        for (int s = 0; s < 2; ++s)
        {
            double e[3];
            for (int j = 0; j < 3; ++j)
                e[j] = v.env[j].tick (kA[j], kD[j], p.op[j].s, kR[j], v.gate);
            // op3 -> op2 -> op1 järjestyksessä (algoritmeissa moduloijalla on aina suurempi numero)
            double y[3] = { 0, 0, 0 };
            for (int j = 2; j >= 0; --j)
            {
                const uint8_t mask = A.mod[j];
                double pmIn = 0, devHz = 0, expOct = 0;
                for (int i = 0; i < 3; ++i)
                {
                    if (! ((mask >> i) & 1)) continue;
                    const double m = y[i];   // moduloijan ulostulo (taso * verho jo mukana)
                    pmIn += m * 1.6;
                    devHz += m * 7.0 * f[i];
                    expOct += m * 3.0;
                }
                double phIn = v.ph[j];
                double inc = f[j] / fs2;
                if (mask)
                {
                    switch (p.fmType)
                    {
                        case fmTZ: inc = (f[j] + devHz) / fs2; break;
                        case fmLin: inc = std::max (0.0, f[j] + devHz) / fs2; break;
                        case fmExp: inc = f[j] * std::pow (2.0, expOct) / fs2; break;
                        default: phIn += pmIn; break;
                    }
                }
                if (j == 2 && p.feedback > 0) phIn += p.feedback * std::min (2.0f, p.bright) * 0.35 * (v.fb1 + v.fb2);
                double w;
                if (j == 0 && p.carrier != cSine)
                {
                    const double d = p.pdDepth * (1.0 - p.pdEnv + p.pdEnv * e[1]) * std::min (1.5, (double) p.bright);
                    w = pdWave (p.carrier, phIn, d);
                }
                else w = wave (p.op[j].wave, phIn);
                const double lvl = p.op[j].level;
                y[j] = isCarrier[j] ? w * e[j] * lvl * velCar * carTilt[j]
                                    : w * e[j] * lvl * lvl * idxMul;       // modulaattori: taso^2 = luontevampi säätö
                if (j == 2) { v.fb2 = v.fb1; v.fb1 = w * e[j]; }
                v.ph[j] += inc;
                v.ph[j] -= std::floor (v.ph[j]);
                if (v.env[j].stage != 0) any = true;
            }
            double out = 0;
            for (int j = 0; j < 3; ++j) if (isCarrier[j]) out += y[j];
            out /= std::max (1.0, nCarriers * 0.75);
            (s == 0 ? out0 : out1) = out;
        }
        // ääni loppuu kun kaikkien kantajien verhot ovat loppuneet
        bool carriersDone = true;
        for (int j = 0; j < 3; ++j) if (isCarrier[j] && v.env[j].stage != 0) carriersDone = false;
        if (carriersDone || ! any) v.active = false;
    }
};
} // namespace pf
