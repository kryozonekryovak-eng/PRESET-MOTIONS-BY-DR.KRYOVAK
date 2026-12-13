#include "PluginEditor.h"

static void drawDiamond(juce::Graphics& g, float cx, float cy, float size, juce::Colour core, juce::Colour shine) {
    juce::Path p;
    p.startNewSubPath(cx, cy - size);
    p.lineTo(cx + size * 0.72f, cy);
    p.lineTo(cx, cy + size);
    p.lineTo(cx - size * 0.72f, cy);
    p.closeSubPath();
    g.setColour(core);
    g.fillPath(p);
    g.setColour(shine);
    g.strokePath(p, juce::PathStrokeType(1.2f));
    g.drawLine(cx - size * 0.72f, cy, cx + size * 0.72f, cy, 0.8f);
    g.drawLine(cx, cy - size, cx, cy + size, 0.8f);
}

VectorJoystick::VectorJoystick(juce::AudioProcessorValueTreeState& apvts) : state(apvts) {}

void VectorJoystick::paint(juce::Graphics& g) {
    auto b = getLocalBounds().toFloat();
    g.setColour(juce::Colour(0xff020617));
    g.fillRoundedRectangle(b, 8.0f);
    g.setColour(juce::Colour(0x6038bdf8));
    g.drawRoundedRectangle(b, 8.0f, 1.5f);

    g.drawVerticalLine(getWidth() / 2, 0.0f, static_cast<float>(getHeight()));
    g.drawHorizontalLine(getHeight() / 2, 0.0f, static_cast<float>(getWidth()));

        g.setColour(juce::Colours::lightgrey);
    g.setFont(10.0f);
    g.drawText("A: SAW", 6, 4, 50, 14, juce::Justification::left);
    g.drawText("B: TRI", getWidth() - 56, 4, 50, 14, juce::Justification::right);
    g.drawText("D: OCT", getWidth() - 56, getHeight() - 18, 50, 14, juce::Justification::right);
    
    float vx = state.getRawParameterValue("vecX")->load();
    float vy = state.getRawParameterValue("vecY")->load();
    float cx = vx * getWidth();
    float cy = vy * getHeight();

    g.setColour(juce::Colour(0xff0f172a));
    g.fillEllipse(cx - 14.0f, cy - 14.0f, 28.0f, 28.0f);
    drawDiamond(g, cx, cy, 9.0f, juce::Colour(0xff38bdf8), juce::Colours::white);
}

void VectorJoystick::mouseDown(const juce::MouseEvent& e) { updateFromMouse(e); }
void VectorJoystick::mouseDrag(const juce::MouseEvent& e) { updateFromMouse(e); }

void VectorJoystick::updateFromMouse(const juce::MouseEvent& e) {
    float nx = juce::jlimit(0.0f, 1.0f, e.position.x / static_cast<float>(getWidth()));    
float ny = juce::jlimit(0.0f, 1.0f, e.position.y / static_cast<float>(getHeight()));
     if (auto* p = state.getParameter("vecX")) p->setValueNotifyingHost(nx);
    if (auto* p = state.getParameter("vecY")) p->setValueNotifyingHost(ny);
    repaint();
}

PresetFlowDarkEditor::PresetFlowDarkEditor(PresetFlowDarkProcessor& p)
    : AudioProcessorEditor(&p), processor(p), vectorPad(p.apvts) {
    setSize(860, 420);
    addAndMakeVisible(vectorPad);

    auto setupSlider = [this](juce::Slider& s) {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 52, 16);
        addAndMakeVisible(s);
    };
    setupSlider(volSlider); setupSlider(atkSlider); setupSlider(susSlider);
    setupSlider(relSlider); setupSlider(hpSlider); setupSlider(lpSlider); setupSlider(delaySlider);

    addAndMakeVisible(prevBtn); addAndMakeVisible(nextBtn);
    prevBtn.onClick = [this] {
        int total = processor.getNumPrograms();
        processor.setCurrentProgram((processor.getCurrentProgram() - 1 + total) % total);
    };
    nextBtn.onClick = [this] {
        processor.setCurrentProgram((processor.getCurrentProgram() + 1) % processor.getNumPrograms());
    };

    lfoBox.addItemList({"1/1", "1/2", "1/4", "1/8", "1/16", "1/32"}, 1);
    gateBox.addItemList({"BOUNCY", "RHYTHMIC", "ARP", "PITCH DN", "PITCH UP", "STUTTER", "GLITCH HOP", "OCT JUMP"}, 1);
    spinBox.addItemList({"OFF", "SLOW", "MED", "FAST"}, 1);
    chordModeBox.addItemList({"PRESET", "MIN", "MAJ"}, 1);
    chordRootBox.addItemList({"A", "A#", "B", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#"}, 1);

    addAndMakeVisible(lfoBox); addAndMakeVisible(gateBox); addAndMakeVisible(spinBox);
    addAndMakeVisible(chordModeBox); addAndMakeVisible(chordRootBox);
    addAndMakeVisible(flickBtn); addAndMakeVisible(scBtn); addAndMakeVisible(gateBtn); addAndMakeVisible(texBtn);

    volAtt = std::make_unique<SliderAtt>(p.apvts, "volume", volSlider);
    atkAtt = std::make_unique<SliderAtt>(p.apvts, "attack", atkSlider);
    susAtt = std::make_unique<SliderAtt>(p.apvts, "sustain", susSlider);
    relAtt = std::make_unique<SliderAtt>(p.apvts, "release", relSlider);
    hpAtt  = std::make_unique<SliderAtt>(p.apvts, "hp", hpSlider);
    lpAtt  = std::make_unique<SliderAtt>(p.apvts, "lp", lpSlider);
    delayAtt = std::make_unique<SliderAtt>(p.apvts, "delayMix", delaySlider);

    lfoAtt = std::make_unique<ComboAtt>(p.apvts, "lfoRate", lfoBox);
    gateAtt = std::make_unique<ComboAtt>(p.apvts, "gateMode", gateBox);
    spinAtt = std::make_unique<ComboAtt>(p.apvts, "spin", spinBox);
    chordModeAtt = std::make_unique<ComboAtt>(p.apvts, "chordMode", chordModeBox);
    chordRootAtt = std::make_unique<ComboAtt>(p.apvts, "chordRoot", chordRootBox);

    flickAtt = std::make_unique<BtnAtt>(p.apvts, "autoFlick", flickBtn);
    scAtt = std::make_unique<BtnAtt>(p.apvts, "sidechain", scBtn);
    gateBtnAtt = std::make_unique<BtnAtt>(p.apvts, "gateOn", gateBtn);
    texAtt = std::make_unique<BtnAtt>(p.apvts, "texturize", texBtn);

    startTimerHz(30);
}

void PresetFlowDarkEditor::timerCallback() { repaint(); }

void PresetFlowDarkEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff020617));

    drawDiamond(g, 20.0f, 28.0f, 7.0f, juce::Colour(0xff38bdf8), juce::Colours::white);
    drawDiamond(g, 840.0f, 28.0f, 7.0f, juce::Colour(0xff38bdf8), juce::Colours::white);
    drawDiamond(g, 20.0f, 400.0f, 6.0f, juce::Colour(0xff0ea5e9), juce::Colours::white);
    drawDiamond(g, 840.0f, 400.0f, 6.0f, juce::Colour(0xff0ea5e9), juce::Colours::white);

    g.setColour(juce::Colour(0xff38bdf8));
    g.setFont(juce::Font(22.0f, juce::Font::bold));
    g.drawText("PRESETFLOW // DARK TRAP", 36, 14, 340, 28, juce::Justification::left);

    g.setColour(juce::Colours::white);
    g.setFont(15.0f);
    g.drawText(processor.getProgramName(processor.getCurrentProgram()), 480, 16, 280, 24, juce::Justification::centred);

    float rms = processor.currentRmsLevel.load();
    float scale = 1.0f + juce::jmin(0.22f, rms * 0.45f);
    float r = 42.0f * scale;
    g.setColour(juce::Colour(0xff1e293b));
    g.fillEllipse(80.0f - r, 145.0f - r, r * 2.0f, r * 2.0f);
    g.setColour(juce::Colour(0xff38bdf8));
    g.drawEllipse(80.0f - r, 145.0f - r, r * 2.0f, r * 2.0f, 2.0f);
    for (int i = 0; i < 8; ++i) {
        float ang = i * 0.785398f;
        drawDiamond(g, 80.0f + std::cos(ang) * (r + 8.0f), 145.0f + std::sin(ang) * (r + 8.0f), 3.5f, juce::Colour(0xffe0f2fe), juce::Colours::white);
    }
}

void PresetFlowDarkEditor::resized() {
    prevBtn.setBounds(430, 16, 36, 26);
    nextBtn.setBounds(770, 16, 36, 26);
    vectorPad.setBounds(160, 70, 200, 160);

    volSlider.setBounds(380, 70, 75, 85);
    atkSlider.setBounds(465, 70, 75, 85);
    susSlider.setBounds(550, 70, 75, 85);
    relSlider.setBounds(635, 70, 75, 85);
    hpSlider.setBounds(380, 165, 75, 85);
    lpSlider.setBounds(465, 165, 75, 85);
    delaySlider.setBounds(550, 165, 75, 85);

    flickBtn.setBounds(20, 270, 110, 28);
    scBtn.setBounds(140, 270, 110, 28);
    gateBtn.setBounds(260, 270, 90, 28);
    texBtn.setBounds(360, 270, 110, 28);

    lfoBox.setBounds(20, 315, 100, 28);
    gateBox.setBounds(130, 315, 130, 28);
    spinBox.setBounds(270, 315, 100, 28);
    chordModeBox.setBounds(380, 315, 100, 28);
    chordRootBox.setBounds(490, 315, 80, 28);
}
