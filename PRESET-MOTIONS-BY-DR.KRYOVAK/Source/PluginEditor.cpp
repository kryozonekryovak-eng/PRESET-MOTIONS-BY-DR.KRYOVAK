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

PluginEditor.cpp

cpp
#include "PluginEditor.h"

//==============================================================================
// Font helper that works on both JUCE 7 and JUCE 8
static juce::Font makeFont(float height, bool bold = false) {
#if JUCE_MAJOR_VERSION >= 8
    return juce::Font(juce::FontOptions(height, bold ? juce::Font::bold : juce::Font::plain));
#else
    return juce::Font(height, bold ? juce::Font::bold : juce::Font::plain);
#endif
}

//==============================================================================
// AlienTechLookAndFeel
//==============================================================================
AlienTechLookAndFeel::AlienTechLookAndFeel() {
    setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xd00b1120));
    setColour(juce::ComboBox::textColourId, juce::Colours::white);
    setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff38bdf8));
    setColour(juce::ComboBox::arrowColourId, juce::Colour(0xffff4db8));

    setColour(juce::PopupMenu::backgroundColourId, juce::Colour(0xff090d1a));
    setColour(juce::PopupMenu::textColourId, juce::Colours::white);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, juce::Colour(0xffff2a85));
    setColour(juce::PopupMenu::highlightedTextColourId, juce::Colours::white);

    setColour(juce::TextButton::buttonColourId, juce::Colour(0xd00f172a));
    setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xd0ff2a85));
    setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    setColour(juce::TextButton::textColourOnId, juce::Colours::white);

    setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
}

void AlienTechLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                            float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                            juce::Slider&) {
    auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(5.0f);
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f;
    auto cx = bounds.getCentreX();
    auto cy = bounds.getCentreY();
    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // track
    juce::Path bgArc;
    bgArc.addCentredArc(cx, cy, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0x500f172a));
    g.strokePath(bgArc, juce::PathStrokeType(2.5f));

    // value arc
    juce::Path valArc;
    valArc.addCentredArc(cx, cy, radius, radius, 0.0f, rotaryStartAngle, angle, true);
    g.setColour(juce::Colour(0xffff6b00));
    g.strokePath(valArc, juce::PathStrokeType(3.0f));

    // octagon knob body
    float r = radius * 0.80f;
    juce::Path oct;
    for (int i = 0; i < 8; ++i) {
        float a = angle + i * 0.785398f;
        float px = cx + std::cos(a) * r;
        float py = cy + std::sin(a) * r;
        if (i == 0) oct.startNewSubPath(px, py);
        else        oct.lineTo(px, py);
    }
    oct.closeSubPath();

    juce::ColourGradient grad(juce::Colour(0xffffbe73), cx - r * 0.4f, cy - r * 0.4f,
                              juce::Colour(0xffea580c), cx + r * 0.6f, cy + r * 0.6f, true);
    g.setGradientFill(grad);
    g.fillPath(oct);

    g.setColour(juce::Colour(0xb0ffffff));
    g.strokePath(oct, juce::PathStrokeType(1.2f));
    for (int i = 0; i < 8; ++i) {
        float a = angle + i * 0.785398f;
        g.drawLine(cx, cy, cx + std::cos(a) * r, cy + std::sin(a) * r, 0.8f);
    }

    // pointer (angle 0 = 12 o'clock in JUCE)
    g.setColour(juce::Colours::white);
    g.drawLine(cx, cy, cx + std::sin(angle) * r, cy - std::cos(angle) * r, 2.2f);
}

void AlienTechLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& b, bool, bool) {
    auto r = b.getLocalBounds().toFloat().reduced(1.5f);
    bool on = b.getToggleState();

    g.setColour(on ? juce::Colour(0xd0ff2a85) : juce::Colour(0xd00b1120));
    g.fillRoundedRectangle(r, 5.0f);
    g.setColour(on ? juce::Colour(0xffff80bf) : juce::Colour(0xff38bdf8));
    g.drawRoundedRectangle(r, 5.0f, 1.5f);

    g.setColour(juce::Colours::white);
    g.setFont(makeFont(11.0f, true));
    g.drawText(b.getButtonText(), r, juce::Justification::centred);
}

//==============================================================================
// Drawing helpers
//==============================================================================
static void drawLed(juce::Graphics& g, float cx, float cy, float targetX, float targetY, juce::Colour c) {
    float ang = std::atan2(targetY - cy, targetX - cx);
    float len = 140.0f;
    float spread = 0.28f;

    juce::Path beam;
    beam.startNewSubPath(cx, cy);
    beam.lineTo(cx + std::cos(ang - spread) * len, cy + std::sin(ang - spread) * len);
    beam.lineTo(cx + std::cos(ang + spread) * len, cy + std::sin(ang + spread) * len);
    beam.closeSubPath();

    juce::ColourGradient beamGrad(c.withAlpha(0.35f), cx, cy, c.withAlpha(0.0f),
                                  cx + std::cos(ang) * len, cy + std::sin(ang) * len, false);
    g.setGradientFill(beamGrad);
    g.fillPath(beam);

    g.setColour(c.withAlpha(0.70f));
    g.fillEllipse(cx - 8.0f, cy - 8.0f, 16.0f, 16.0f);
    g.setColour(juce::Colours::white);
    g.fillEllipse(cx - 3.5f, cy - 3.5f, 7.0f, 7.0f);
}

static void drawSubwoofer(juce::Graphics& g, float cx, float cy, float r) {
    g.setColour(juce::Colour(0xff1e293b));
    g.fillEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f);
    g.setColour(juce::Colour(0xff64748b));
    g.drawEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f, 2.0f);

    for (int i = 0; i < 8; ++i) {
        float a = i * 0.785398f;
        float sx = cx + std::cos(a) * (r * 0.90f);
        float sy = cy + std::sin(a) * (r * 0.90f);
        g.setColour(juce::Colour(0xff020617));
        g.fillEllipse(sx - 2.5f, sy - 2.5f, 5.0f, 5.0f);
    }

    float rSur = r * 0.80f;
    g.setColour(juce::Colour(0xff090d16));
    g.fillEllipse(cx - rSur, cy - rSur, rSur * 2.0f, rSur * 2.0f);

    float rCone = r * 0.66f;
    juce::ColourGradient coneGrad(juce::Colour(0xff334155), cx - rCone * 0.3f, cy - rCone * 0.3f,
                                  juce::Colour(0xff020617), cx + rCone * 0.6f, cy + rCone * 0.6f, true);
    g.setGradientFill(coneGrad);
    g.fillEllipse(cx - rCone, cy - rCone, rCone * 2.0f, rCone * 2.0f);

    g.saveState();
    juce::Path clip;
    clip.addEllipse(cx - rCone, cy - rCone, rCone * 2.0f, rCone * 2.0f);
    g.reduceClipRegion(clip);
    g.setColour(juce::Colour(0x28ffffff));
    for (float d = -rCone; d < rCone; d += 5.0f) {
        g.drawLine(cx + d, cy - rCone, cx + d, cy + rCone, 0.7f);
        g.drawLine(cx - rCone, cy + d, cx + rCone, cy + d, 0.7f);
    }
    g.restoreState();
}

//==============================================================================
// VectorJoystick
//==============================================================================
VectorJoystick::VectorJoystick(juce::AudioProcessorValueTreeState& apvts) : state(apvts) {}

void VectorJoystick::paint(juce::Graphics& g) {
    auto b = getLocalBounds().toFloat();
    g.setColour(juce::Colour(0xb8050814));
    g.fillRoundedRectangle(b, 8.0f);
    g.setColour(juce::Colour(0x9038bdf8));
    g.drawRoundedRectangle(b, 8.0f, 1.5f);

    g.setColour(juce::Colour(0x40ffffff));
    g.drawVerticalLine(getWidth() / 2, 0.0f, static_cast<float>(getHeight()));
    g.drawHorizontalLine(getHeight() / 2, 0.0f, static_cast<float>(getWidth()));

    g.setColour(juce::Colours::white);
    g.setFont(10.0f);
    g.drawText("A: SAW", 6, 4, 52, 14, juce::Justification::left);
    g.drawText("B: TRI", getWidth() - 58, 4, 52, 14, juce::Justification::right);
    g.drawText("C: SQR", 6, getHeight() - 18, 52, 14, juce::Justification::left);
    g.drawText("D: OCT", getWidth() - 58, getHeight() - 18, 52, 14, juce::Justification::right);

    // normalised 0..1 values, so this works whatever range the parameters use
    float vx = 0.5f, vy = 0.5f;
    if (auto* px = state.getParameter("vecX")) vx = px->getValue();
    if (auto* py = state.getParameter("vecY")) vy = py->getValue();

    float bx = getWidth() * 0.5f;     // joystick base
    float by = getHeight() * 0.55f;
    float cx = vx * getWidth();       // stick head
    float cy = vy * getHeight();

    for (int i = 3; i >= 1; --i) {
        float rw = 12.0f + i * 7.0f;
        float rh = 8.0f + i * 5.0f;
        g.setColour(juce::Colour(i % 2 == 0 ? 0xff1e293b : 0xff090d16));
        g.fillEllipse(bx - rw, by - rh, rw * 2.0f, rh * 2.0f);
        g.setColour(juce::Colour(0xff475569));
        g.drawEllipse(bx - rw, by - rh, rw * 2.0f, rh * 2.0f, 1.0f);
    }

    g.setColour(juce::Colour(0xff94a3b8));
    g.drawLine(bx, by, cx, cy, 6.0f);

    g.setColour(juce::Colour(0xff0f172a));
    g.fillRoundedRectangle(cx - 11.0f, cy - 14.0f, 22.0f, 28.0f, 6.0f);
    g.setColour(juce::Colour(0xffff1e56));
    g.fillRoundedRectangle(cx - 12.0f, cy - 16.0f, 24.0f, 10.0f, 4.0f);
    g.setColour(juce::Colours::white);
    g.drawRoundedRectangle(cx - 11.0f, cy - 14.0f, 22.0f, 28.0f, 6.0f, 1.2f);
}

void VectorJoystick::mouseDown(const juce::MouseEvent& e) {
    if (auto* px = state.getParameter("vecX")) px->beginChangeGesture();
    if (auto* py = state.getParameter("vecY")) py->beginChangeGesture();
    updateFromMouse(e);
}

void VectorJoystick::mouseDrag(const juce::MouseEvent& e) { updateFromMouse(e); }

void VectorJoystick::mouseUp(const juce::MouseEvent&) {
    if (auto* px = state.getParameter("vecX")) px->endChangeGesture();
    if (auto* py = state.getParameter("vecY")) py->endChangeGesture();
}

void VectorJoystick::updateFromMouse(const juce::MouseEvent& e) {
    if (getWidth() <= 0 || getHeight() <= 0) return;

    float nx = juce::jlimit(0.0f, 1.0f, e.position.x / static_cast<float>(getWidth()));
    float ny = juce::jlimit(0.0f, 1.0f, e.position.y / static_cast<float>(getHeight()));
    if (auto* px = state.getParameter("vecX")) px->setValueNotifyingHost(nx);
    if (auto* py = state.getParameter("vecY")) py->setValueNotifyingHost(ny);
    repaint();
}

//==============================================================================
// PresetFlowDarkEditor
//==============================================================================
PresetFlowDarkEditor::PresetFlowDarkEditor(PresetFlowDarkProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p), vectorPad(p.apvts) {
    setLookAndFeel(&alienLnf);
    setSize(860, 420);
    addAndMakeVisible(vectorPad);

    auto setupSlider = [this](juce::Slider& s) {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 52, 16);
        addAndMakeVisible(s);
    };
    setupSlider(volSlider); setupSlider(atkSlider); setupSlider(susSlider);
    setupSlider(relSlider); setupSlider(hpSlider);  setupSlider(lpSlider);
    setupSlider(delaySlider);

    prevBtn.setButtonText("<");
    nextBtn.setButtonText(">");
    addAndMakeVisible(prevBtn);
    addAndMakeVisible(nextBtn);
    prevBtn.onClick = [this] {
        int total = juce::jmax(1, audioProcessor.getNumPrograms());
        audioProcessor.setCurrentProgram((audioProcessor.getCurrentProgram() - 1 + total) % total);
    };
    nextBtn.onClick = [this] {
        int total = juce::jmax(1, audioProcessor.getNumPrograms());
        audioProcessor.setCurrentProgram((audioProcessor.getCurrentProgram() + 1) % total);
    };

    lfoBox.addItemList({ "1/1", "1/2", "1/4", "1/8", "1/16", "1/32" }, 1);
    gateBox.addItemList({ "BOUNCY", "RHYTHMIC", "ARP", "PITCH DN", "PITCH UP", "STUTTER", "GLITCH HOP", "OCT JUMP" }, 1);
    spinBox.addItemList({ "OFF", "SLOW", "MED", "FAST" }, 1);
    chordModeBox.addItemList({ "PRESET", "MIN", "MAJ" }, 1);
    chordRootBox.addItemList({ "A", "A#", "B", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#" }, 1);

    addAndMakeVisible(lfoBox);
    addAndMakeVisible(gateBox);
    addAndMakeVisible(spinBox);
    addAndMakeVisible(chordModeBox);
    addAndMakeVisible(chordRootBox);

    flickBtn.setButtonText("AUTO FLICK");
    scBtn.setButtonText("SIDE CHAINZ");
    gateBtn.setButtonText("GATED FX");
    texBtn.setButtonText("TEXTURE");
    addAndMakeVisible(flickBtn);
    addAndMakeVisible(scBtn);
    addAndMakeVisible(gateBtn);
    addAndMakeVisible(texBtn);

    volAtt   = std::make_unique<SliderAtt>(p.apvts, "volume",   volSlider);
    atkAtt   = std::make_unique<SliderAtt>(p.apvts, "attack",   atkSlider);
    susAtt   = std::make_unique<SliderAtt>(p.apvts, "sustain",  susSlider);
    relAtt   = std::make_unique<SliderAtt>(p.apvts, "release",  relSlider);
    hpAtt    = std::make_unique<SliderAtt>(p.apvts, "hp",       hpSlider);
    lpAtt    = std::make_unique<SliderAtt>(p.apvts, "lp",       lpSlider);
    delayAtt = std::make_unique<SliderAtt>(p.apvts, "delayMix", delaySlider);

    lfoAtt       = std::make_unique<ComboAtt>(p.apvts, "lfoRate",   lfoBox);
    gateAtt      = std::make_unique<ComboAtt>(p.apvts, "gateMode",  gateBox);
    spinAtt      = std::make_unique<ComboAtt>(p.apvts, "spin",      spinBox);
    chordModeAtt = std::make_unique<ComboAtt>(p.apvts, "chordMode", chordModeBox);
    chordRootAtt = std::make_unique<ComboAtt>(p.apvts, "chordRoot", chordRootBox);

    flickAtt   = std::make_unique<BtnAtt>(p.apvts, "autoFlick", flickBtn);
    scAtt      = std::make_unique<BtnAtt>(p.apvts, "sidechain", scBtn);
    gateBtnAtt = std::make_unique<BtnAtt>(p.apvts, "gateOn",    gateBtn);
    texAtt     = std::make_unique<BtnAtt>(p.apvts, "texturize", texBtn);

    startTimerHz(30);
}

PresetFlowDarkEditor::~PresetFlowDarkEditor() {
    stopTimer();
    setLookAndFeel(nullptr);
}

void PresetFlowDarkEditor::timerCallback() { repaint(); }

void PresetFlowDarkEditor::paint(juce::Graphics& g) {
    // iridescent background
    juce::ColourGradient iri(juce::Colour(0xffe2e8f0), 0.0f, 0.0f,
                             juce::Colour(0xffa855f7), static_cast<float>(getWidth()), static_cast<float>(getHeight()), false);
    iri.addColour(0.45, juce::Colour(0xff38bdf8));
    g.setGradientFill(iri);
    g.fillAll();

    // side tick marks
    g.setColour(juce::Colour(0x60ffffff));
    for (int i = 0; i < 12; ++i) {
        float y = 30.0f + i * 32.0f;
        g.drawLine(0.0f, y, 42.0f, y, 1.4f);
        g.drawLine(static_cast<float>(getWidth() - 42), y, static_cast<float>(getWidth()), y, 1.4f);
    }

    // glass panel
    g.setColour(juce::Colour(0x88f1f5f9));
    g.fillRoundedRectangle(14.0f, 14.0f, getWidth() - 28.0f, getHeight() - 28.0f, 12.0f);
    g.setColour(juce::Colour(0xc0ffffff));
    g.drawRoundedRectangle(14.0f, 14.0f, getWidth() - 28.0f, getHeight() - 28.0f, 12.0f, 1.8f);

    // corner LEDs
    drawLed(g, 24.0f, 24.0f, 140.0f, 200.0f, juce::Colour(0xff00b4ff));
    drawLed(g, getWidth() - 24.0f, 24.0f, 140.0f, 200.0f, juce::Colour(0xffff1e56));
    drawLed(g, 24.0f, getHeight() - 24.0f, 140.0f, 200.0f, juce::Colour(0xffff1e56));
    drawLed(g, getWidth() - 24.0f, getHeight() - 24.0f, 140.0f, 200.0f, juce::Colour(0xff00b4ff));

    // title
    g.setColour(juce::Colour(0xff0f172a));
    g.setFont(makeFont(18.0f, true));
    g.drawText("PRESET-FLOW BY DR.KRYOVAK", 46, 18, 360, 26, juce::Justification::left);

    // preset name box
    g.setColour(juce::Colour(0xd0050814));
    g.fillRoundedRectangle(474.0f, 18.0f, 290.0f, 26.0f, 5.0f);
    g.setColour(juce::Colour(0xffa855f7));
    g.drawRoundedRectangle(474.0f, 18.0f, 290.0f, 26.0f, 5.0f, 1.2f);
    g.setColour(juce::Colours::white);
    g.setFont(14.0f);
    g.drawText(audioProcessor.getProgramName(audioProcessor.getCurrentProgram()),
               478, 19, 282, 24, juce::Justification::centred);

    // pulsing subwoofer
    float rms = audioProcessor.currentRmsLevel.load();
    float scale = 1.0f + juce::jmin(0.20f, rms * 0.50f);
    drawSubwoofer(g, 84.0f, 154.0f, 48.0f * scale);

    // knob labels
    g.setColour(juce::Colour(0xff0f172a));
    g.setFont(makeFont(10.5f, true));
    const char* topLabels[] = { "MASTER", "ATTACK", "SUSTAIN", "RELEASE" };
    for (int i = 0; i < 4; ++i)
        g.drawText(topLabels[i], 160 + i * 85, 154, 75, 14, juce::Justification::centred);

    const char* botLabels[] = { "HIGHPASS", "LOWPASS", "DELAY" };
    for (int i = 0; i < 3; ++i)
        g.drawText(botLabels[i], 160 + i * 85, 249, 75, 14, juce::Justification::centred);
}

void PresetFlowDarkEditor::resized() {
    prevBtn.setBounds(430, 18, 36, 26);
    nextBtn.setBounds(772, 18, 36, 26);
    vectorPad.setBounds(650, 72, 180, 170);

    // top row of knobs
    volSlider.setBounds(160, 70, 75, 84);
    atkSlider.setBounds(245, 70, 75, 84);
    susSlider.setBounds(330, 70, 75, 84);
    relSlider.setBounds(415, 70, 75, 84);

    // bottom row of knobs
    hpSlider.setBounds(160, 165, 75, 84);
    lpSlider.setBounds(245, 165, 75, 84);
    delaySlider.setBounds(330, 165, 75, 84);

    // dropdowns
    lfoBox.setBounds(40, 290, 110, 26);
    gateBox.setBounds(160, 290, 140, 26);
    spinBox.setBounds(310, 290, 100, 26);
    chordModeBox.setBounds(420, 290, 110, 26);
    chordRootBox.setBounds(540, 290, 80, 26);

    // toggle buttons
    flickBtn.setBounds(40, 335, 130, 30);
    scBtn.setBounds(180, 335, 130, 30);
    gateBtn.setBounds(320, 335, 130, 30);
    texBtn.setBounds(460, 335, 130, 30);
}
