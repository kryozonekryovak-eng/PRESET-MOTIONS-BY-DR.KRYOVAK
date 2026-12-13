#include "PluginEditor.h"

static juce::Font makeFont(float height, bool bold = false) {
    return juce::Font(height, bold ? juce::Font::bold : juce::Font::plain);
}

AlienTechLookAndFeel::AlienTechLookAndFeel() {
    setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xd00b1120));
    setColour(juce::ComboBox::textColourId, juce::Colours::white);
    setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff38bdf8));
    setColour(juce::PopupMenu::backgroundColourId, juce::Colour(0xff090d1a));
    setColour(juce::PopupMenu::highlightedBackgroundColourId, juce::Colour(0xffff2a85));
}

void AlienTechLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                            float sliderPos, float rotaryStartAngle, float rotaryEndAngle, juce::Slider&) {
    auto radius = juce::jmin(width / 2, height / 2) - 5.0f;
    auto cx = x + width * 0.5f;
    auto cy = y + height * 0.5f;
    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    g.setColour(juce::Colour(0xffff6b00));
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 2.0f);
    g.setColour(juce::Colours::white);
    g.drawLine(cx, cy, cx + std::sin(angle) * radius, cy - std::cos(angle) * radius, 2.0f);
}

void AlienTechLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& b, bool, bool) {
    auto r = b.getLocalBounds().toFloat().reduced(2.0f);
    g.setColour(b.getToggleState() ? juce::Colour(0xd0ff2a85) : juce::Colour(0xd00b1120));
    g.fillRoundedRectangle(r, 4.0f);
    g.setColour(juce::Colours::white);
    g.drawText(b.getButtonText(), r, juce::Justification::centred);
}

VectorJoystick::VectorJoystick(juce::AudioProcessorValueTreeState& apvts) : state(apvts) {}
void VectorJoystick::paint(juce::Graphics& g) {
    g.setColour(juce::Colour(0xb8050814));
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 8.0f);
}
void VectorJoystick::mouseDown(const juce::MouseEvent& e) { updateFromMouse(e); }
void VectorJoystick::mouseDrag(const juce::MouseEvent& e) { updateFromMouse(e); }
void VectorJoystick::mouseUp(const juce::MouseEvent&) {}
void VectorJoystick::updateFromMouse(const juce::MouseEvent& e) {
    float nx = juce::jlimit(0.0f, 1.0f, (float)e.position.x / getWidth());
    float ny = juce::jlimit(0.0f, 1.0f, (float)e.position.y / getHeight());
    if (auto* p = state.getParameter("vecX")) p->setValueNotifyingHost(nx);
    if (auto* p = state.getParameter("vecY")) p->setValueNotifyingHost(ny);
    repaint();
}

PresetFlowDarkEditor::PresetFlowDarkEditor(PresetFlowDarkProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p), vectorPad(p.apvts) {
    setLookAndFeel(&alienLnf);
    addAndMakeVisible(vectorPad);
    auto setupSlider = [this](juce::Slider& s) {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 15);
        addAndMakeVisible(s);
    };
    setupSlider(volSlider); setupSlider(atkSlider); setupSlider(susSlider); setupSlider(relSlider);
    setupSlider(hpSlider); setupSlider(lpSlider); setupSlider(delaySlider);
    volAtt = std::make_unique<Attachment>(audioProcessor.apvts, "volume", volSlider);
    setSize(860, 420);
    startTimerHz(30);
}
PresetFlowDarkEditor::~PresetFlowDarkEditor() { stopTimer(); setLookAndFeel(nullptr); }
void PresetFlowDarkEditor::timerCallback() { repaint(); }
void PresetFlowDarkEditor::paint(juce::Graphics& g) {
    juce::ColourGradient iri(juce::Colour(0xffe2e8f0), 0, 0, juce::Colour(0xffa855f7), (float)getWidth(), (float)getHeight(), false);
    g.setGradientFill(iri);
    g.fillAll();
    g.setColour(juce::Colours::white);
    g.setFont(makeFont(20.0f, true));
    g.drawText("PRESET-FLOW BY DR.KRYOVAK", 20, 20, 400, 30, juce::Justification::left);
}
void PresetFlowDarkEditor::resized() {
    vectorPad.setBounds(650, 70, 180, 170);
    volSlider.setBounds(160, 70, 80, 90);
}
