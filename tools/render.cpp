// Pikkufm:n demot ilman JUCEa:  g++ -O2 -std=c++17 -Ilib/kirjasto/include tools/render.cpp -o render && ./render kansio
#include "../Source/Engine.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>
using namespace pf;

static void wav (const std::string& path, const std::vector<float>& L, const std::vector<float>& R, int sr)
{
    FILE* f = std::fopen (path.c_str(), "wb"); if (! f) return;
    auto u32 = [f] (uint32_t v) { std::fwrite (&v, 4, 1, f); }; auto u16 = [f] (uint16_t v) { std::fwrite (&v, 2, 1, f); };
    const uint32_t n = (uint32_t) L.size();
    std::fwrite ("RIFF", 1, 4, f); u32 (36 + n * 4); std::fwrite ("WAVEfmt ", 1, 8, f);
    u32 (16); u16 (1); u16 (2); u32 (sr); u32 (sr * 4); u16 (4); u16 (16); std::fwrite ("data", 1, 4, f); u32 (n * 4);
    for (uint32_t i = 0; i < n; ++i)
        for (float v : { L[i], R[i] }) { int16_t s = (int16_t) std::lround (std::clamp (v, -1.f, 1.f) * 32767); std::fwrite (&s, 2, 1, f); }
    std::fclose (f);
}

struct Ev { double t; int note; float vel; bool on; };

static int fails = 0;
static void scene (const std::string& dir, const char* name, const Params& p, const std::vector<Ev>& ev, double secs, float maxPk = 1.0f)
{
    const int sr = 48000; Engine e; e.setParams (p); e.prepare (sr);
    const int N = (int) (secs * sr); std::vector<float> L (N), R (N);
    size_t k = 0; int pos = 0;
    auto t0 = std::chrono::steady_clock::now();
    while (pos < N)
    {
        int next = N;
        if (k < ev.size()) next = std::min (N, (int) (ev[k].t * sr));
        while (pos < next) { int n = std::min (64, next - pos); e.render (&L[pos], &R[pos], n); pos += n; }
        while (k < ev.size() && (int) (ev[k].t * sr) <= pos) { if (ev[k].on) e.noteOn (ev[k].note, ev[k].vel); else e.noteOff (ev[k].note); ++k; }
    }
    const double cpu = std::chrono::duration<double> (std::chrono::steady_clock::now() - t0).count() / secs * 100;
    double rms = 0; float pk = 0; bool fin = true;
    for (int i = 0; i < N; ++i) { rms += L[i] * L[i]; pk = std::max (pk, std::abs (L[i])); fin &= std::isfinite (L[i]); }
    rms = std::sqrt (rms / N);
    const bool ok = fin && rms > 0.02 && pk < maxPk;
    if (! ok) ++fails;
    std::printf ("%s %-22s rms %.3f  huippu %.2f  cpu %.1f %%\n", ok ? "  ok  " : "  FAIL", name, rms, pk, cpu);
    if (! dir.empty()) wav (dir + "/" + name + ".wav", L, R, sr);
}

static std::vector<Ev> seq (const std::vector<int>& notes, double step, double gate, int reps = 1, float vel = 0.9f)
{
    std::vector<Ev> ev; double t = 0.05;
    for (int r = 0; r < reps; ++r)
        for (size_t i = 0; i < notes.size(); ++i)
        {
            if (notes[i] >= 0) { ev.push_back ({ t, notes[i], vel * (i % 4 == 0 ? 1.0f : 0.7f), true }); ev.push_back ({ t + step * gate, notes[i], 0, false }); }
            t += step;
        }
    return ev;
}

// presetit jaetaan pluginin kanssa
#include "../Source/Presets.h"

int main (int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : "";
    const double s16 = 60.0 / 130.0 / 4.0;
    auto chord = [] (std::vector<int> notes, double on, double off, float vel = 0.8f)
    { std::vector<Ev> ev; for (int n : notes) { ev.push_back ({ on, n, vel, true }); ev.push_back ({ off, n, 0, false }); } return ev; };
    const auto& pr = presets();
    for (size_t i = 0; i < pr.size(); ++i)
    {
        const Params& p = pr[i].p;
        std::vector<Ev> ev;
        if (p.arpOn) ev = chord ({ 57, 60, 64, 67 }, 0.05, 3.8, 0.9f);
        else if (p.mono) ev = seq ({ 33, 45, 33, 36, 33, 43, 45, 33, 40, 33, 45, 33, 36, 48, 43, 40 }, s16, 0.55, 2);
        else { ev = seq ({ 60, 64, 67, 72, -1, 67, 64, -1 }, s16 * 2, 0.8); auto c = chord ({ 48, 55, 64 }, 2.1, 3.4); ev.insert (ev.end(), c.begin(), c.end()); }
        char name[64]; std::snprintf (name, 64, "%02d_%s", (int) i, pr[i].file);
        scene (dir, name, p, ev, 4.2);
    }
    { // kaikki algoritmit ja tyypit: äärellinen ja ei hiljainen
        int bad = 0;
        for (int a = 0; a < kAlgs; ++a) for (int t = 0; t < 4; ++t) for (int c = 0; c < 5; ++c)
        {
            Params p; p.alg = a; p.fmType = t; p.carrier = c; p.feedback = 1; p.bright = 2;
            for (auto& o : p.op) { o.level = 1; o.wave = (a + t + c) % kWaves; }
            Engine e; e.setParams (p); e.prepare (48000); e.noteOn (60, 1.0f);
            std::vector<float> L (9600), R (9600); e.render (L.data(), R.data(), 9600);
            double rms = 0; bool fin = true; for (float x : L) { rms += x * x; fin &= std::isfinite (x); }
            if (! fin || rms / 9600 < 1e-6) ++bad;
        }
        if (bad) ++fails;
        std::printf ("%s kaikki algoritmit × tyypit × kantajat: %d huonoa\n", bad ? "  FAIL" : "  ok  ", bad);
    }
    { // vapautus
        Params p; Engine e; e.setParams (p); e.prepare (48000); e.noteOn (60, 1.0f);
        std::vector<float> L (48000), R (48000);
        for (int b = 0; b < 3; ++b) { e.render (L.data(), R.data(), 48000); if (b == 0) e.noteOff (60); }
        const bool ok = e.activeVoices() == 0; if (! ok) ++fails;
        std::printf ("%s vapautus: aktiivisia ääniä %d\n", ok ? "  ok  " : "  FAIL", e.activeVoices());
    }
    std::printf (fails ? "%d VIRHETTÄ\n" : "KAIKKI OK\n", fails);
    return fails ? 1 : 0;
}
