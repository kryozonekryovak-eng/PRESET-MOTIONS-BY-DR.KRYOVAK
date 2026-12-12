#pragma once
#include <JuceHeader.h>
#include <vector>

enum class DarkTrapCategory { Synth, Leads, FX, Pads, Bells, Flutes, Brass };

struct DarkTrapPreset {
    juce::String id;
    juce::String name;
    DarkTrapCategory category;
    int waveform;
    float detuneCents;
    float subMix;
    float fmRatio;
    float fmDepth;
    float cutoff;
    float reso;
    float attack;
    float decay;
    float sustain;
    float release;
    std::vector<int> notes;
};

inline const std::vector<DarkTrapPreset>& getDarkTrapPresets() {
    static const std::vector<DarkTrapPreset> presets = {
        { "001", "Obsidian Poly",      DarkTrapCategory::Synth,  0, 18.f, 0.35f, 1.0f,   0.f, 2200.f, 3.2f, 0.02f, 0.35f, 0.40f, 0.45f, {48, 51, 55, 56} },
        { "002", "Curse Arpeggio",     DarkTrapCategory::Synth,  1, 12.f, 0.25f, 2.0f,  40.f, 3100.f, 4.5f, 0.008f,0.22f, 0.20f, 0.25f, {53, 56, 60, 61} },
        { "003", "Razor Whistle",0, 24.f, 0.15f,1.0f,   0.f, 5200.f, 5.5f, 0.01f, 0.20f, 0.75f, 0.30f, {60, 63, 67, 68} },
        { "004", "Venom Glide",        DarkTrapCategory::Leads,  1, 14.f, 0.30f, 1.5f,  65.f, 3800.f, 4.0f, 0.015f,0.25f, 0.70f, 0.35f, {65, 68, 72, 73} },
        { "005", "Void Sweep FX",      DarkTrapCategory::FX,     0, 45.f, 0.20f, 3.5f, 180.f, 1600.f, 8.5f, 0.08f, 0.45f, 0.30f, 0.60f, {43, 49, 55, 61} },
        { "006", "Glitch Siren",       DarkTrapCategory::FX,     2, 30.f, 0.10f, 5.0f, 240.f, 4200.f, 7.0f, 0.005f,0.30f, 0.40f, 0.40f, {67, 61, 67, 60} },
        { "007", "Shadow Choir Pad",   DarkTrapCategory::Pads,   0, 28.f, 0.40f, 1.0f,   0.f, 1400.f, 2.0f, 0.22f, 0.50f, 0.85f, 0.90f, {48, 55, 56, 63} },
        { "008", "Cryo Abyss Pad",     DarkTrapCategory::Pads,   2, 22.f, 0.50f, 2.0f,  25.f, 1100.f, 2.8f, 0.25f, 0.60f, 0.80f, 1.00f, {41, 48, 53, 56} },
        { "009", "Phantom Bell",       Dark3,  6.f, 0.00f, 3.0f, 210.f, 6500.f, 1.5f, 0.004f,0.55f, 0.08f, 0.70f, {72, 75, 79, 80} },
        { "010", "Graveyard Chime",    DarkTrapCategory::Bells,  2,  8.f, 0.00f, 4.2f, 280.f, 5800.f, 2.2f, 0.003f,0.60f, 0.05f, 0.80f, {67, 72, 73, 79} },
        { "011", "Haunted Flute",      DarkTrapCategory::Flutes, 2,  5.f, 0.00f, 1.0f,  15.f, 2800.f, 2.5f, 0.06f, 0.25f, 0.70f, 0.35f, {60, 63, 65, 63} },
        { "012", "Midnight Shakuhachi",DarkTrapCategory::Flutes, 3,  7.f, 0.00f, 2.0f,  30.f, 3200.f, 3.0f, 0.05f, 0.20f, 0.65f, 0.30f, {65, 68, 72, 68} },
        { "013", "Hellfire Brass",     DarkTrapCategory::Brass,  0, 20.f, 0.60f, 1.0f,   0.f, 1900.f, 3.4f, 0.04f, 0.30f, 0.75f, 0.35f, {36, 43, 48, 49} },
        { "014", "War Horn",           DarkTrapCategory::Brass,  0, 26.f, 0.70f, 1.0f,  20.f, 1500.f, 4.0f, 0.06f, 0.35f, 0.80f, 0.45f, {33, 40, 45, 46} }
    };
    return presets;
}
