#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class VectorJoystick : public juce::Component {
public:
    VectorJoystick(juce::AudioProcessorValueTreeState& apvts);
    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;

private:
    juce::AudioProcessorValueTreeState& state;
    void updateFromMouse(const juce::MouseEvent& e);
};

class PresetFlowDarkEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit PresetFlowDarkEditor(PresetFlowDarkProcessor&);
    ~PresetFlowDarkEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    PresetFlowDarkProcessor& processor;
    VectorJoystick vectorPad;
    juce::Slider volSlider, atkSlider, susSlider, relSlider, hpSlider, lpSlider, delaySlider;
    juce::TextButton prevBtn { "<" }, nextBtn { ">" };
    juce::ComboBox lfoBox, gateBox, spinBox, chordModeBox, chordRootBox;
    juce::ToggleButton flickBtn { "AUTO-FLICK" }, scBtn { "SIDECHAIN" }, gateBtn { "GATE" }, texBtn { "TEXTURIZE" };

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using BtnAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAtt> volAtt, atkAtt, susAtt, relAtt, hpAtt, lpAtt, delayAtt;
    std::unique_ptr<ComboAtt> lfoAtt, gateAtt, spinAtt, chordModeAtt, chordRootAtt;
    std::unique_ptr<BtnAtt> flickAtt, scAtt, gateBtnAtt, texAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PresetFlowDarkEditor)
};
