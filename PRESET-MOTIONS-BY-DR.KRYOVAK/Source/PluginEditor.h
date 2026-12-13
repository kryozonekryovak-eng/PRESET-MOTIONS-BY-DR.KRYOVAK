#include "PluginEditor.h"

AlienTechLookAndFeel::AlienTechLookAndFeel() {
    setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
}

PresetFlowDarkEditor::PresetFlowDarkEditor(PresetFlowDarkProcessor& p)
    : AudioProcessorEditor(&p), processor(p) {
    setLookAndFeel(&alienLnf);
    setSize(860, 420);
}

void PresetFlowDarkEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colours::black);
}

void PresetFlowDarkEditor::resized() {}
