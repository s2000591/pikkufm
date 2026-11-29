#pragma once
// Tehdaspresetit moottorin Params-muodossa (ei JUCEa): plugin ja demotyökalu käyttävät samoja.
#include <vector>
#include "Engine.h"

namespace pf
{
struct Preset { const char* name; const char* file; Params p; };

inline OpParams op (int coarse, float fine, float level, float a, float d, float s, float r, int wave = 0)
{
    OpParams o; o.coarse = coarse; o.fine = fine; o.level = level; o.a = a; o.d = d; o.s = s; o.r = r; o.wave = wave;
    return o;
}

inline const std::vector<Preset>& presets()
{
    static const std::vector<Preset> list = []
    {
        std::vector<Preset> v;
        auto add = [&v] (const char* n, const char* f, auto fn) { Params p; fn (p); v.push_back ({ n, f, p }); };

        add ("Init", "init", [] (Params& p) {
            p.op[0] = op (1, 0, 0.8f, 0.002f, 0.6f, 0.7f, 0.3f);
            p.op[1] = op (1, 0, 0.5f, 0.002f, 0.5f, 0.3f, 0.3f);
            p.op[2] = op (1, 0, 0.0f, 0.002f, 0.5f, 0.3f, 0.3f);
        });
        add ("EP", "ep", [] (Params& p) {
            p.alg = 3;
            p.op[0] = op (1, 0, 0.9f, 0.001f, 2.5f, 0.0f, 0.5f);
            p.op[1] = op (1, 0, 0.55f, 0.001f, 1.2f, 0.1f, 0.5f);
            p.op[2] = op (14, 0, 0.18f, 0.001f, 0.25f, 0.0f, 0.2f);
            p.velBright = 0.8f; p.spring = 0.2f;
        });
        add ("Basso", "basso", [] (Params& p) {
            p.mono = true; p.glide = 0.03f;
            p.op[0] = op (1, 0, 0.9f, 0.001f, 0.8f, 0.6f, 0.08f);
            p.op[1] = op (1, 0, 0.7f, 0.001f, 0.25f, 0.2f, 0.1f);
            p.op[2] = op (1, 0, 0.4f, 0.001f, 0.15f, 0.1f, 0.1f);
            p.feedback = 0.5f; p.spring = 0; p.tune = -12;
        });
        add ("Kello", "kello", [] (Params& p) {
            p.alg = 1;
            p.op[0] = op (1, 0, 0.8f, 0.001f, 4.0f, 0.0f, 3.0f);
            p.op[1] = op (3, 0.5f, 0.6f, 0.001f, 3.0f, 0.0f, 3.0f);
            p.op[2] = op (1, 0.41f, 0.4f, 0.001f, 1.0f, 0.0f, 1.0f);
            p.spring = 0.35f; p.volumeDb = -4;
        });
        add ("Brass", "brass", [] (Params& p) {
            p.op[0] = op (1, 0, 0.85f, 0.06f, 0.4f, 0.8f, 0.2f);
            p.op[1] = op (1, 0, 0.65f, 0.08f, 0.3f, 0.6f, 0.2f);
            p.op[2] = op (1, 0, 0.3f, 0.05f, 0.3f, 0.5f, 0.2f);
            p.feedback = 0.3f; p.velBright = 0.6f; p.spring = 0.15f;
            p.lfoPitch = 0.12f; p.lfoDelay = 0.5f;
        });
        add ("Pluck", "pluck", [] (Params& p) {
            p.alg = 1;
            p.op[0] = op (1, 0, 0.85f, 0.001f, 0.6f, 0.0f, 0.3f);
            p.op[1] = op (2, 0, 0.7f, 0.001f, 0.12f, 0.0f, 0.1f, 1);
            p.op[2] = op (5, 0, 0.3f, 0.001f, 0.05f, 0.0f, 0.05f);
            p.spring = 0.2f;
        });
        add ("Urut", "urut", [] (Params& p) {
            p.alg = 5;
            p.op[0] = op (1, 0, 0.8f, 0.005f, 0.5f, 1.0f, 0.06f);
            p.op[1] = op (2, 0, 0.6f, 0.005f, 0.5f, 1.0f, 0.06f);
            p.op[2] = op (4, 0, 0.45f, 0.005f, 0.5f, 1.0f, 0.06f);
            p.lfoPitch = 0.08f; p.lfoRate = 6.5f; p.lfoDelay = 0.0f; p.spring = 0.2f; p.volumeDb = -2;
        });
        add ("Goa-lead", "goa_lead", [] (Params& p) {
            p.fmType = fmTZ; p.mono = true; p.glide = 0.05f;
            p.op[0] = op (1, 0, 0.85f, 0.002f, 0.6f, 0.8f, 0.2f);
            p.op[1] = op (2, 0, 0.6f, 0.002f, 0.5f, 0.5f, 0.2f);
            p.op[2] = op (1, 0.01f, 0.5f, 0.002f, 0.4f, 0.4f, 0.2f);
            p.feedback = 0.4f; p.filt = filtKatkarapu; p.cutoff = 3000; p.reso = 0.5f;
            p.distType = 0; p.dist = 0.4f; p.distMix = 0.3f; p.lfoPitch = 0.15f; p.lfoDelay = 0.4f; p.spring = 0.15f; p.volumeDb = 5;
        });
        add ("Pew", "pew", [] (Params& p) {
            p.fmType = fmExp;
            p.op[0] = op (1, 0, 0.85f, 0.001f, 0.3f, 0.0f, 0.2f);
            p.op[1] = op (1, 0, 0.9f, 0.001f, 0.15f, 0.0f, 0.1f);
            p.op[2] = op (1, 0, 0.0f, 0.001f, 0.1f, 0.0f, 0.1f);
            p.spring = 0.25f;
        });
        add ("PD-saha", "pd_saha", [] (Params& p) {
            p.carrier = cPdSaw; p.pdDepth = 0.8f; p.pdEnv = 0.6f;
            p.op[0] = op (1, 0, 0.8f, 0.5f, 1.0f, 0.9f, 1.2f);
            p.op[1] = op (1, 0, 0.0f, 0.8f, 2.0f, 0.5f, 1.2f);
            p.op[2] = op (1, 0, 0.0f, 0.01f, 0.5f, 0.0f, 0.3f);
            p.spring = 0.3f; p.lfoPitch = 0.06f;
        });
        add ("PD-reso", "pd_reso", [] (Params& p) {
            p.carrier = cPdReso; p.pdDepth = 0.9f; p.pdEnv = 0.9f;
            p.op[0] = op (1, 0, 0.8f, 0.001f, 0.8f, 0.0f, 0.3f);
            p.op[1] = op (1, 0, 0.0f, 0.001f, 0.3f, 0.1f, 0.3f);
            p.op[2] = op (1, 0, 0.0f, 0.01f, 0.5f, 0.0f, 0.3f);
            p.spring = 0.2f;
        });
        add ("Goa-arp", "goa_arp", [] (Params& p) {
            p.arpOn = true; p.arpRate = 3; p.arpMode = arpUpDown; p.arpOct = 2; p.arpGate = 0.5f;
            p.alg = 1;
            p.op[0] = op (1, 0, 0.85f, 0.001f, 0.4f, 0.0f, 0.15f);
            p.op[1] = op (2, 0, 0.6f, 0.001f, 0.1f, 0.0f, 0.1f);
            p.op[2] = op (3, 0, 0.35f, 0.001f, 0.06f, 0.0f, 0.05f);
            p.filt = filtKumiankka; p.cutoff = 1500; p.reso = 0.6f; p.dist = 0.3f; p.distMix = 0.4f; p.spring = 0.15f; p.volumeDb = 6; p.dist = 0.5f; p.distMix = 0.6f;
        });
        add ("Kilkatus", "kilkatus", [] (Params& p) {
            p.alg = 2;
            p.op[0] = op (1, 0, 0.8f, 0.001f, 0.25f, 0.0f, 0.2f);
            p.op[1] = op (3, 0.7f, 0.7f, 0.001f, 0.2f, 0.0f, 0.2f);
            p.op[2] = op (7, 0.3f, 0.6f, 0.001f, 0.08f, 0.0f, 0.05f);
            p.feedback = 0.6f; p.spring = 0.2f; p.volumeDb = 1;
        });
        return v;
    }();
    return list;
}
} // namespace pf
