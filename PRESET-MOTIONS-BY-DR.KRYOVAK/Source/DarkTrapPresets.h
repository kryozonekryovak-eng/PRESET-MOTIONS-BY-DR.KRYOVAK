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
    #pragma once
#include <JuceHeader.h>
#include <vector>

enum class DarkTrapCategory { Synth, Leads, FX, Pads, Bells, Flutes, Brass, Plucks, Keys, Strings, Stabs };

struct DarkTrapPreset {
    juce::String id;
    juce::String name;
    DarkTrapCategory category;
    int waveform;      // 0=Saw, 1=Square, 2=Triangle, 3=Sine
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
        // Dark Synth (001-005)
        { "001", "Abyssal Poly",         DarkTrapCategory::Synth,   0, 22.f, 0.40f, 1.0f,   0.f, 1850.f, 3.6f, 0.015f,0.38f, 0.45f, 0.50f, {48, 51, 55, 56} },
        { "002", "Monolith Saw",         DarkTrapCategory::Synth,   0, 28.f, 0.50f, 1.0f,   0.f, 1600.f, 4.1f, 0.02f, 0.42f, 0.55f, 0.48f, {45, 48, 52, 53} },
        { "003", "Eclipse Analog",       DarkTrapCategory::Synth,   1, 16.f, 0.30f, 2.0f,  30.f, 2100.f, 3.3f, 0.01f, 0.30f, 0.40f, 0.35f, {50, 53, 57, 58} },
        { "004", "Dusk Matrix",          DarkTrapCategory::Synth,   2, 14.f, 0.25f, 2.5f,  45.f, 2500.f, 2.9f, 0.012f,0.35f, 0.35f, 0.42f, {53, 56, 60, 61} },
        { "005", "Netherworld Poly",     DarkTrapCategory::Synth,   0, 24.f, 0.45f, 1.5f,  20.f, 1950.f, 3.8f, 0.018f,0.40f, 0.50f, 0.55f, {43, 46, 50, 51} },
        // Aggressive Clean Leads - No Distortion (006-010)
        { "006", "Guillotine Saw",       DarkTrapCategory::Leads,   0, 26.f, 0.20f, 1.0f,   0.f, 6400.f, 4.8f, 0.005f,0.18f, 0.85f, 0.22f, {60, 63, 67, 68} },
        { "007", "Predator Square",      DarkTrapCategory::Leads,   1, 18.f, 0.25f, 1.0f,   0.f, 5800.f, 5.2f, 0.004f,0.20f, 0.80f, 0.25f, {65, 68, 72, 73} },
        { "008", "Switchblade Lead",     DarkTrapCategory::Leads,   0, 30.f, 0.15f, 2.0f,  35.f, 7200.f, 4.5f, 0.003f,0.15f, 0.90f, 0.20f, {62, 65, 69, 70} },
        { "009", "Barracuda Mono",       DarkTrapCategory::Leads,   1, 12.f, 0.35f, 1.5f,  25.f, 5100.f, 5.8f, 0.006f,0.22f, 0.82f, 0.24f, {67, 70, 74, 75} },
        { "010", "Kestrel Piercer",      DarkTrapCategory::Leads,   0, 20.f, 0.10f, 1.0f,   0.f, 7800.f, 4.0f, 0.004f,0.16f, 0.88f, 0.18f, {69, 72, 76, 77} },
        // FX (011-014)
        { "011", "Shatter Drone",        DarkTrapCategory::FX,      2, 48.f, 0.25f, 5.5f, 220.f, 2600.f, 8.2f, 0.06f, 0.50f, 0.35f, 0.70f, {48, 54, 60, 66} },
        { "012", "Sonar Ping FX",        DarkTrapCategory::FX,      3,  8.f, 0.00f, 4.5f, 190.f, 4800.f, 6.8f, 0.002f,0.35f, 0.10f, 0.80f, {72, 66, 72, 65} },
        { "013", "Spectral Turbine",     DarkTrapCategory::FX,      0, 40.f, 0.30f, 6.0f, 260.f, 2200.f, 8.8f, 0.12f, 0.45f, 0.40f, 0.65f, {41, 47, 53, 59} },
        { "014", "Maelstrom Sweep",      DarkTrapCategory::FX,      1, 36.f, 0.20f, 4.2f, 210.f, 3400.f, 7.5f, 0.09f, 0.40f, 0.30f, 0.60f, {45, 51, 57, 63} },
        // Pads (015-018)
        { "015", "Subzero Mist",         DarkTrapCategory::Pads,    2, 24.f, 0.45f, 1.5f,  20.f, 1150.f, 2.2f, 0.28f, 0.55f, 0.85f, 1.10f, {48, 55, 56, 63} },
        { "016", "Cemetery Veil",        DarkTrapCategory::Pads,    0, 32.f, 0.35f, 1.0f,   0.f, 1050.f, 2.5f, 0.32f, 0.60f, 0.88f, 1.25f, {41, 48, 53, 56} },
        { "017", "Hollow Cathedral",     DarkTrapCategory::Pads,    1, 20.f, 0.55f, 2.0f,  15.f,  980.f, 3.0f, 0.25f, 0.50f, 0.82f, 1.05f, {38, 45, 46, 53} },
        { "018", "Astral Shroud",        DarkTrapCategory::Pads,    3, 18.f, 0.30f, 2.5f,  30.f, 1450.f, 1.9f, 0.35f, 0.52f, 0.90f, 1.20f, {45, 52, 53, 60} },
        // Bells (019-022)
        { "019", "Frostbite Chime",      DarkTrapCategory::Bells,   3,  5.f, 0.00f, 3.2f, 200.f, 6800.f, 1.4f, 0.003f,0.52f, 0.06f, 0.72f, {72, 75, 79, 80} },
        { "020", "Ashen Carillon",       DarkTrapCategory::Bells,   2,  7.f, 0.05f, 4.1f, 260.f, 5600.f, 2.1f, 0.004f,0.62f, 0.08f, 0.85f, {67, 72, 73, 79} },
        { "021", "Midnight Celesta",     3,  4.f, 0.00f, 2.8f, 170.f, 6200.f, 1.6f, 0.002f,0.48f, 0.05f, 0.65f, {74, 77, 81, 82} },
        { "022", "Iron Gong Bell",       DarkTrapCategory::Bells,   1, 11.f, 0.15f, 3.8f, 240.f, 4200.f, 2.6f, 0.005f,0.68f, 0.10f, 0.95f, {60, 63, 67, 68} },
        // Flutes (023-026)
        { "023", "Wraith Bamboo",        DarkTrapCategory::Flutes,  2,  6.f, 0.00f, 1.0f,  18.f, 2700.f, 2.4f, 0.055f,0.24f, 0.70f, 0.36f, {60, 63, 65, 63} },
        { "024", "Dusk Piccolo",         DarkTrapCategory::Flutes,  3,  8.f, 0.00f, 2.0f,  28.f, 3400.f, 2.8f, 0.045f,0.20f, 0.68f, 0.30f, {65, 68, 72, 68} },
        { "025", "Cryptic Recorder",     DarkTrapCategory::Flutes,  2,  5.f, 0.05f, 1.5f,  22.f, 2500.f, 2.1f, 0.05f, 0.22f, 0.74f, 0.34f, {62, 65, 69, 65} },
        { "026", "Foggy Bansuri",        DarkTrapCategory::Flutes,  3,  9.f, 0.00f, 2.5f,  35.f, 3100.f, 3.2f, 0.065f,0.26f, 0.72f, 0.40f, {67, 70, 74, 70} },
        // Brass, Horns & Trumpets (027-033)
        { "027", "Goliath Brass",        DarkTrapCategory::Brass,   0, 22.f, 0.65f, 1.0f,   0.f, 1800.f, 3.5f, 0.045f,0.32f, 0.78f, 0.38f, {36, 43, 48, 49} },
        { "028", "Valhalla Horn",        DarkTrapCategory::Brass,   0, 28.f, 0.70f, 1.0f,  18.f, 1450.f, 3.9f, 0.065f,0.36f, 0.82f, 0.46f, {33, 40, 45, 46} },
        { "029", "Crimson Trumpet",      DarkTrapCategory::Brass,   0, 16.f, 0.30f, 1.5f,  25.f, 3200.f, 3.1f, 0.025f,0.25f, 0.75f, 0.28f, {53, 56, 60, 61} },
        { "030", "Sovereign French Horn",DarkTrapCategory::Brass,   2, 14.f, 0.55f, 1.0f,  12.f, 1650.f, 2.8f, 0.07f, 0.35f, 0.80f, 0.42f, {41, 48, 53, 54} },
        { "031", "Siege Bugle",          DarkTrapCategory::Brass,   1, 18.f, 0.40f, 2.0f,  30.f, 2800.f, 3.4f, 0.02f, 0.26f, 0.76f, 0.30f, {48, 55, 60, 61} },
        { "032", "Colossus Brass",       DarkTrapCategory::Brass,   0, 30.f, 0.75f, 1.0f,  15.f, 1350.f, 4.2f, 0.05f, 0.38f, 0.84f, 0.45f, {31, 38, 43, 44} },
        { "033", "Vanguard Trumpet",     DarkTrapCategory::Brass,   0, 15.f, 0.25f, 1.5f,  20.f, 3500.f, 3.0f, 0.022f,0.22f, 0.74f, 0.26f, {55, 58, 62, 63} },
        // Plucks (034-038)
        { "034", "Obsidian Pizz",        DarkTrapCategory::Plucks,  0, 12.f, 0.15f, 2.0f,  40.f, 2900.f, 3.5f, 0.002f,0.20f, 0.05f, 0.22f, {60, 63, 67, 68} },
        { "035", "Venomous Harp",        DarkTrapCategory::Plucks,  2, 10.f, 0.10f, 3.0f,  60.f, 3400.f, 2.8f, 0.002f,0.28f, 0.04f, 0.32f, {65, 68, 72, 73} },
        { "036", "Shadow Koto",          DarkTrapCategory::Plucks,  1, 14.f, 0.20f, 2.5f,  75.f, 2600.f, 4.2f, 0.003f,0.24f, 0.06f, 0.26f, {57, 60, 64, 65} },
        { "037", "Nocturnal Kalimb",     DarkTrapCategory::Plucks,  3,  6.f, 0.00f, 2.0f,  50.f, 3100.f, 2.0f, 0.002f,0.22f, 0.04f, 0.28f, {67, 70, 74, 75} },
        { "038", "Razor Mandolin",       DarkTrapCategory::Plucks,  0, 16.f, 0.15f, 1.5f,  35.f, 3800.f, 3.6f, 0.002f,0.18f, 0.05f, 0.20f, {62, 65, 69, 70} },
        // Dark Keys - Dark Rhodes & Dark Piano (039-043)
        { "039", "Shadow Rhodes",        DarkTrapCategory::Keys,    2,  8.f, 0.25f, 2.0f,  28.f, 1850.f, 1.8f, 0.004f,0.45f, 0.32f, 0.55f, {48, 51, 55, 60} },
        { "040", "Midnight Felt Piano",  DarkTrapCategory::Keys,    2,  6.f, 0.20f, 1.0f,  15.f, 1550.f, 1.5f, 0.003f,0.50f, 0.25f, 0.60f, {45, 48, 52, 57} },
        { "041", "Ashen Tine EP",        DarkTrapCategory::Keys,    3,  7.f, 0.15f, 3.0f,  42.f, 2200.f, 2.0f, 0.003f,0.42f, 0.28f, 0.50f, {50, 53, 57, 62} },
        { "042", "Grand Coffin Piano",   DarkTrapCategory::Keys,    0,  9.f, 0.30f, 1.0f,  10.f, 1750.f, 2.2f, 0.004f,0.55f, 0.22f, 0.65f, {43, 46, 50, 55} },
        { "043", "Hollow Wurlitz",       DarkTrapCategory::Keys,    1, 10.f, 0.20f, 2.0f,  35.f, 1950.f, 2.4f, 0.005f,0.38f, 0.30f, 0.45f, {53, 56, 60, 65} },
        // Dark Strings (044-046)
        { "044", "mourning Cello",       DarkTrapCategory::Strings, 0, 20.f, 0.45f, 1.0f,   0.f, 1450.f, 2.6f, 0.16f, 0.45f, 0.85f, 0.75f, {36, 43, 48, 51} },
        { "045", "Vampire Ensemble",     DarkTrapCategory::Strings, 0, 28.f, 0.35f, 1.5f,  15.f, 2100.f, 2.8f, 0.18f, 0.50f, 0.88f, 0.85f, {48, 51, 55, 60} },
        { "046", "Gothic Viola",         DarkTrapCategory::Strings, 2, 18.f, 0.30f, 1.0f,  10.f, 1750.f, 2.4f, 0.14f, 0.42f, 0.82f, 0.70f, {45, 48, 52, 57} },
        // Dark 1-Shot Stabs (047-050)
        { "047", "Guillotine Stab",      DarkTrapCategory::Stabs,   0, 24.f, 0.55f, 1.0f,   0.f, 3600.f, 4.8f, 0.002f,0.14f, 0.02f, 0.16f, {48, 51, 55, 60} },
        { "048", "Subterranean Hit",     DarkTrapCategory::Stabs,   1, 20.f, 0.70f, 2.0f,  45.f, 2800.f, 5.2f, 0.002f,0.16f, 0.02f, 0.18f, {41, 44, 48, 53} },
        { "049", "Orchestral Doom Stab", DarkTrapCategory::Stabs,   0, 30.f, 0.60f, 1.5f,  30.f, 3200.f, 4.5f, 0.003f,0.18f, 0.03f, 0.22f, {43, 46, 50, 55} },
        { "050", "Ironclad Chord Hit",1, 22.f, 0.50f, 2.5f,  55.f, 3400.f, 5.0f, 0.002f,0.15f, 0.02f, 0.15f, {45, 48, 52, 57} }
    };
    return presets;
}
