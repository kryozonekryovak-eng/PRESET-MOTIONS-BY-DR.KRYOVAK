#pragma once

#include "PluginProcessor.h"   // must bring in JUCE and declare PresetFlowDarkProcessor

//==============================================================================
// Custom look for knobs, toggle buttons, combo boxes and popup menus
class AlienTechLookAndFeel : public juce::LookAndFeel_V4 {
public:
    AlienTechLookAndFeel();

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider& slider) override;

    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool shouldDrawButtonAsHighlighted,
                          bool shouldDrawButtonAsDown) override;
};

//==============================================================================
// XY pad bound to the "vecX" / "vecY" parameters
class VectorJoystick : public juce::Component {
public:
    explicit VectorJoystick(juce::AudioProcessorValueTreeState& apvts);

    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;
    void mouseUp(const juce::MouseEvent& e) override;

private:
    void updateFromMouse(const juce::MouseEvent& e);

    juce::AudioProcessorValueTreeState& state;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VectorJoystick)
};

//==============================================================================
class PresetFlowDarkEditor : public juce::AudioProcessorEditor,
                             private juce::Timer {
public:
    explicit PresetFlowDarkEditor(PresetFlowDarkProcessor& p);
    ~PresetFlowDarkEditor() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using BtnAtt    = juce::AudioProcessorValueTreeState::ButtonAttachment;

    // NOTE: member order matters. Look-and-feel first (destroyed last),
    // attachments last (destroyed before the controls they point at).
    PresetFlowDarkProcessor& audioProcessor;
    AlienTechLookAndFeel alienLnf;

    VectorJoystick vectorPad;

    juce::Slider volSlider, atkSlider, susSlider, relSlider, hpSlider, lpSlider, delaySlider;
    juce::TextButton prevBtn, nextBtn;
    juce::ComboBox lfoBox, gateBox, spinBox, chordModeBox, chordRootBox;
    juce::ToggleButton flickBtn, scBtn, gateBtn, texBtn;

    std::unique_ptr<SliderAtt> volAtt, atkAtt, susAtt, relAtt, hpAtt, lpAtt, delayAtt;
    std::unique_ptr<ComboAtt>  lfoAtt, gateAtt, spinAtt, chordModeAtt, chordRootAtt;
    std::unique_ptr<BtnAtt>    flickAtt, scAtt, gateBtnAtt, texAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PresetFlowDarkEditor)
};
