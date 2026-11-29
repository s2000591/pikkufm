#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <vector>
#include "Engine.h"
#include "Presets.h"

namespace pf
{
inline juce::String u8 (const char* s) { return juce::String::fromUTF8 (s); }

namespace id
{
    inline constexpr auto alg = "alg", fmType = "fmType", carrier = "carrier", pdDepth = "pdDepth", pdEnv = "pdEnv";
    inline constexpr auto feedback = "feedback", bright = "bright", punch = "punch", velBright = "velBright", soft = "soft";
    inline constexpr auto lfoRate = "lfoRate", lfoShape = "lfoShape", lfoDelay = "lfoDelay", lfoPitch = "lfoPitch", lfoIndex = "lfoIndex";
    inline constexpr auto arpOn = "arpOn", arpMode = "arpMode", arpRate = "arpRate", arpOct = "arpOct", arpGate = "arpGate";
    inline constexpr auto filt = "filt", cutoff = "cutoff", reso = "reso", distType = "distType", dist = "dist", distMix = "distMix";
    inline constexpr auto mono = "mono", glide = "glide", tune = "tune", spring = "spring", volume = "volume";
}
// operaattorikohtaiset: "o1Coarse" jne.
inline juce::String opId (int op, const char* what) { return "o" + juce::String (op + 1) + what; }

inline const juce::StringArray& algNames() { static const juce::StringArray n { "1", "2", "3", "4", "5", "6" }; return n; }
inline const juce::StringArray& fmTypeNames() { static const juce::StringArray n { "PM", "TZ", "LIN", "EXP" }; return n; }
inline const juce::StringArray& carrierNames() { static const juce::StringArray n { "SINI", "SAHA", "KANTTI", "PULSSI", "RESO" }; return n; }
inline const juce::StringArray& waveNames()
{ static const juce::StringArray n { "SINI", "PUOLISINI", "TASASUUNT", "NELJANNES", "TUPLA", "TUPLATASAS", "PEHMEA", "KARKI" }; return n; }
inline const juce::StringArray& lfoShapeNames() { static const juce::StringArray n { "SINI", "KOLMIO", "KANTTI", "S&H" }; return n; }
inline const juce::StringArray& arpModeNames() { static const juce::StringArray n { "YLOS", "ALAS", "YLOS-ALAS", "SATUNNAINEN", "SOITETTU" }; return n; }
inline const juce::StringArray& arpRateNames() { static const juce::StringArray n { "1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32" }; return n; }
inline const juce::StringArray& filtNames() { static const juce::StringArray n { "POIS", "KATKARAPU", "KUMIANKKA" }; return n; }
inline const juce::StringArray& distNames() { static const juce::StringArray n { "RAT", "OVERDRIVE", "FUZZ", "TAITTAJA", "MURSKA",
                                                                         "TS808", "BIG MUFF", "DS-1", "DIST+", "FUZZ FACE", "OCTAVIA", "HM-2", "KLON" }; return n; }

inline juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> v;
    auto fl = [&] (const String& pid, const String& name, NormalisableRange<float> r, float def, std::function<String (float, int)> toText = nullptr)
    {
        auto attr = AudioParameterFloatAttributes();
        if (toText) attr = attr.withStringFromValueFunction (toText);
        v.push_back (std::make_unique<AudioParameterFloat> (ParameterID { pid, 1 }, name, r, def, attr));
    };
    auto ch = [&] (const String& pid, const String& name, const StringArray& items, int def)
    { v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { pid, 1 }, name, items, def)); };
    auto bo = [&] (const String& pid, const String& name, bool def)
    { v.push_back (std::make_unique<AudioParameterBool> (ParameterID { pid, 1 }, name, def)); };
    auto skewed = [] (float lo, float hi, float centre) { NormalisableRange<float> r (lo, hi); r.setSkewForCentre (centre); return r; };
    auto pct = [] (float x, int) { return String (roundToInt (x * 100.0f)) + " %"; };
    auto secs = [] (float x, int) { return x < 1.0f ? String (roundToInt (x * 1000.0f)) + " ms" : String (x, 2) + " s"; };

    ch (id::alg, "Algoritmi", algNames(), 0);
    ch (id::fmType, "Modulaatio", fmTypeNames(), 0);
    ch (id::carrier, "Kantaja", carrierNames(), 0);
    fl (id::pdDepth, "PD-syvyys", { 0.0f, 1.0f }, 0.5f, pct);
    fl (id::pdEnv, "PD-verho", { 0.0f, 1.0f }, 0.5f, pct);
    for (int o = 0; o < 3; ++o)
    {
        const String n = "OP" + String (o + 1) + " ";
        v.push_back (std::make_unique<AudioParameterInt> (ParameterID { opId (o, "Coarse"), 1 }, n + "Karkea", 0, 16, 1,
            AudioParameterIntAttributes().withStringFromValueFunction ([] (int x, int) { return x == 0 ? String ("0.5") : String (x); })));
        fl (opId (o, "Fine"), n + "Hieno", { 0.0f, 0.99f }, 0.0f, [] (float x, int) { return "+" + String (roundToInt (x * 100.0f)) + " %"; });
        bo (opId (o, "Fixed"), n + u8 ("Kiinteä"), false);
        fl (opId (o, "Hz"), n + "Hz", skewed (1.0f, 4000.0f, 200.0f), 440.0f, [] (float x, int) { return String (x, x < 10 ? 2 : 0) + " Hz"; });
        fl (opId (o, "Level"), n + "Taso", { 0.0f, 1.0f }, o == 0 ? 0.8f : (o == 1 ? 0.5f : 0.0f), pct);
        ch (opId (o, "Wave"), n + "Aalto", waveNames(), 0);
        fl (opId (o, "A"), n + "A", skewed (0.001f, 10.0f, 0.2f), 0.002f, secs);
        fl (opId (o, "D"), n + "D", skewed (0.003f, 10.0f, 0.6f), o == 0 ? 0.6f : 0.5f, secs);
        fl (opId (o, "S"), n + "S", { 0.0f, 1.0f }, o == 0 ? 0.7f : 0.3f, pct);
        fl (opId (o, "R"), n + "R", skewed (0.003f, 10.0f, 0.6f), 0.3f, secs);
    }
    fl (id::feedback, "Feedback", { 0.0f, 1.0f }, 0.0f, pct);
    fl (id::bright, "Kirkkaus", { 0.0f, 2.0f }, 1.0f, pct);
    fl (id::punch, "Isku", { -1.0f, 1.0f }, 0.0f, [] (float x, int) { return std::abs (x) < 0.01f ? String ("0") : (x > 0 ? "+" : "") + String (roundToInt (x * 100.0f)); });
    fl (id::velBright, u8 ("Vel→kirkkaus"), { 0.0f, 1.0f }, 0.5f, pct);
    fl (id::soft, "Pehmeys", { 0.0f, 1.0f }, 0.0f, pct);
    fl (id::lfoRate, "LFO-nopeus", skewed (0.05f, 20.0f, 3.0f), 5.0f, [] (float x, int) { return String (x, 2) + " Hz"; });
    ch (id::lfoShape, "LFO-muoto", lfoShapeNames(), 0);
    fl (id::lfoDelay, "LFO-viive", skewed (0.0f, 5.0f, 0.6f), 0.3f, secs);
    fl (id::lfoPitch, "Vibrato", { 0.0f, 1.0f }, 0.0f, [] (float x, int) { return String (roundToInt (x * 100.0f)) + " snt"; });
    fl (id::lfoIndex, "LFO-indeksi", { 0.0f, 1.0f }, 0.0f, pct);
    bo (id::arpOn, "Arpeggiaattori", false);
    ch (id::arpMode, "Arp-tila", arpModeNames(), 0);
    ch (id::arpRate, "Arp-nopeus", arpRateNames(), 3);
    v.push_back (std::make_unique<AudioParameterInt> (ParameterID { id::arpOct, 1 }, "Arp-oktaavit", 1, 3, 1));
    fl (id::arpGate, "Arp-gate", { 0.05f, 1.0f }, 0.5f, pct);
    ch (id::filt, "Suodin", filtNames(), 0);
    NormalisableRange<float> cut (60.0f, 18000.0f, [] (float a, float b, float x) { return a * std::pow (b / a, x); },
                                  [] (float a, float b, float v) { return std::log (v / a) / std::log (b / a); });
    fl (id::cutoff, "Cutoff", cut, 8000.0f, [] (float x, int) { return x < 1000 ? String (roundToInt (x)) + " Hz" : String (x / 1000.0f, 2) + " kHz"; });
    fl (id::reso, "Reso", { 0.0f, 1.0f }, 0.2f, pct);
    ch (id::distType, u8 ("Särötyyppi"), distNames(), 0);
    fl (id::dist, u8 ("Särö"), { 0.0f, 1.0f }, 0.4f, pct);
    fl (id::distMix, u8 ("Särö-mix"), { 0.0f, 1.0f }, 0.0f, pct);
    bo (id::mono, "Mono", false);
    fl (id::glide, "Liuku", skewed (0.0f, 1.0f, 0.15f), 0.0f, secs);
    fl (id::tune, "Viritys", { -24.0f, 24.0f }, 0.0f, [] (float x, int) { return String (x, 2) + " st"; });
    fl (id::spring, "Jousi", { 0.0f, 1.0f }, 0.1f, pct);
    fl (id::volume, "Voimakkuus", { -30.0f, 6.0f }, 0.0f, [] (float x, int) { return String (x, 1) + " dB"; });
    return { v.begin(), v.end() };
}

// parametrit -> moottori
template <typename Get> Params paramsFrom (Get p)
{
    Params e;
    e.alg = (int) p (id::alg); e.fmType = (int) p (id::fmType); e.carrier = (int) p (id::carrier);
    e.pdDepth = p (id::pdDepth); e.pdEnv = p (id::pdEnv);
    for (int o = 0; o < 3; ++o)
    {
        auto& x = e.op[o];
        x.coarse = (int) std::lround (p (opId (o, "Coarse"))); x.fine = p (opId (o, "Fine"));
        x.fixed = p (opId (o, "Fixed")) > 0.5f; x.fixedHz = p (opId (o, "Hz")); x.level = p (opId (o, "Level"));
        x.wave = (int) p (opId (o, "Wave"));
        x.a = p (opId (o, "A")); x.d = p (opId (o, "D")); x.s = p (opId (o, "S")); x.r = p (opId (o, "R"));
    }
    e.feedback = p (id::feedback); e.bright = p (id::bright); e.punch = p (id::punch); e.velBright = p (id::velBright); e.soft = p (id::soft);
    e.lfoRate = p (id::lfoRate); e.lfoShape = (int) p (id::lfoShape); e.lfoDelay = p (id::lfoDelay); e.lfoPitch = p (id::lfoPitch);
    e.lfoIndex = p (id::lfoIndex);
    e.arpOn = p (id::arpOn) > 0.5f; e.arpMode = (int) p (id::arpMode); e.arpRate = (int) p (id::arpRate);
    e.arpOct = (int) std::lround (p (id::arpOct)); e.arpGate = p (id::arpGate);
    e.filt = (int) p (id::filt); e.cutoff = p (id::cutoff); e.reso = p (id::reso);
    e.distType = (int) p (id::distType); e.dist = p (id::dist); e.distMix = p (id::distMix);
    e.mono = p (id::mono) > 0.5f; e.glide = p (id::glide); e.tune = p (id::tune); e.spring = p (id::spring); e.volumeDb = p (id::volume);
    return e;
}

// moottori -> parametrit (presetit)
template <typename Set> void paramsTo (const Params& e, Set set)
{
    set (id::alg, (float) e.alg); set (id::fmType, (float) e.fmType); set (id::carrier, (float) e.carrier);
    set (id::pdDepth, e.pdDepth); set (id::pdEnv, e.pdEnv);
    for (int o = 0; o < 3; ++o)
    {
        const auto& x = e.op[o];
        set (opId (o, "Coarse"), (float) x.coarse); set (opId (o, "Fine"), x.fine); set (opId (o, "Fixed"), x.fixed ? 1.0f : 0.0f);
        set (opId (o, "Hz"), x.fixedHz); set (opId (o, "Level"), x.level); set (opId (o, "Wave"), (float) x.wave);
        set (opId (o, "A"), x.a); set (opId (o, "D"), x.d); set (opId (o, "S"), x.s); set (opId (o, "R"), x.r);
    }
    set (id::feedback, e.feedback); set (id::bright, e.bright); set (id::punch, e.punch); set (id::velBright, e.velBright); set (id::soft, e.soft);
    set (id::lfoRate, e.lfoRate); set (id::lfoShape, (float) e.lfoShape); set (id::lfoDelay, e.lfoDelay); set (id::lfoPitch, e.lfoPitch);
    set (id::lfoIndex, e.lfoIndex);
    set (id::arpOn, e.arpOn ? 1.0f : 0.0f); set (id::arpMode, (float) e.arpMode); set (id::arpRate, (float) e.arpRate);
    set (id::arpOct, (float) e.arpOct); set (id::arpGate, e.arpGate);
    set (id::filt, (float) e.filt); set (id::cutoff, e.cutoff); set (id::reso, e.reso);
    set (id::distType, (float) e.distType); set (id::dist, e.dist); set (id::distMix, e.distMix);
    set (id::mono, e.mono ? 1.0f : 0.0f); set (id::glide, e.glide); set (id::tune, e.tune); set (id::spring, e.spring); set (id::volume, e.volumeDb);
}
} // namespace pf
