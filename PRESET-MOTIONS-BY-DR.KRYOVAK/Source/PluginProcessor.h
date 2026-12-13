#pragma once
#include <JuceHeader.h>
#include "DarkTrapPresets.h"

class PresetFlowDarkProcessor : public juce::AudioProcessor {
public:
    PresetFlowDarkProcessor();
    ~PresetFlowDarkProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }

    const jugetName() const override { return JucePlugin_Name; } override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }

    int getNumPrograms() override { return static_cast<int>(getDarkTrapPresets().size()); }
    int getCurrentProgram() override { return currentPresetIndex.load(); }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;
    std::atomic<int> currentPresetIndex { 0 };
    std::atomic<float> currentRmsLevel { 0.0f };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    struct Voice {
        bool active = false;
        int midiNote = 0;
        float velocity = 0.0f;
        double phaseA = 0.0, phaseB = 0.0, phaseC = 0.0, phaseD = 0.0, phaseSub = 0.0, phaseFm = 0.0;
        double envTime = 0.0;
        bool releasing = false;
        double releaseStartVal = 0.0;
        double releaseTime = 0.0;
    };

    static constexpr int kNumVoices = 8;
    std::array<Voice, kNumVoices> voices;

    juce::dsp::StateVariableTPTFilter<float> hpFilterL, hpFilterR;
    juce::dsp::StateVariableTPTFilter<float> lpFilterL, lpFilterR;

delayBufL, delayBufR; = 0.0;
    double stepSampleCounter = 0.0;
    int stepIndex = 0;
    double currentSampleRate = 44100.0;

    void noteOn(int note, float vel);
    void noteOff(int note);
    float renderOsc(int type, double phase);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PresetFlowDarkProcessor)
};
