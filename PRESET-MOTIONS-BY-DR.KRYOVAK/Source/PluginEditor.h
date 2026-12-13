#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class VectorJoystick : public juce::Component {
public:
    explicit VectorJoystick(juce::AudioProcessorValueTreeState& apvts);
    void paint(g) override;;
    void mouseDrag(const juce::MouseEvent& e) override;
private:
    void updateFromMouse(conste);juce::AudioProcessorEditor, private juce::Timer {explicit PresetFlowDarkEditor(PresetFlowDarkProcessor&);
    ~PresetFlowDarkEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

private:
    PresetFlowDarkProcessor& processor;
    VectorJoystick vectorPad;

    juce::Slider volSlider, atkSlider, susSlider, relSlider, hpSlider, lpSlider, delaySlider;
    prevBtn{"<"}, nextBtn{">"};Box, chordModeBox, chordRootBox;
    juce::ToggleButton flickBtn{"AUTO-FLICK"}, scBtn{"SIDECHAIN"}, gateBtn{"GATE FX"}, texBtn{"TEXTURIZE"};

    using SliderAtt = juce::AudioProcessorValueusing ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using BtnAtt    = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAtt> volAtt, atkAtt, susAtt, relAtt, hpAtt, lpAtt, delayAtt;
    std::unique_ptr<ComboAtt> lfoAtt, gateAtt, spinAtt, chordModeAtt, chordRootAtt;
    std::unique_ptr<BtnAtt> flickAtt, scAtt, gateBtnAtt, texAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PresetFlowDarkEditor)
};
