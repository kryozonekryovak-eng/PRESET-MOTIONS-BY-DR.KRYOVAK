#include "PluginProcessor.h"
#include "PluginEditor.h"

PresetFlowDarkProcessor::PresetFlowDarkProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput("Output", juce::AudioChannelSet::stereo(), true))
    , apvts(*this, nullptr, juce::Identifier("PresetFlowDark"), createParameterLayout())
{
}

void PresetFlowDarkProcessor::prepareToPlay(double sampleRate, int /*samplesPerBlock*/) {
    currentSampleRate = sampleRate;
}

void PresetFlowDarkProcessor::releaseResources() {}

bool PresetFlowDarkProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return true;
}

void PresetFlowDarkProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& /*midi*/) {
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
}

juce::AudioProcessorEditor* PresetFlowDarkProcessor::createEditor() {
    return new PresetFlowDarkEditor(*this);
}

const juce::String PresetFlowDarkProcessor::getProgramName(int index) {
    return getDarkTrapPresets()[index].name;
}

void PresetFlowDarkProcessor::setCurrentProgram(int index) {
    currentPresetIndex.store(index);
}

void PresetFlowDarkProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void PresetFlowDarkProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessorValueTreeState::ParameterLayout PresetFlowDarkProcessor::createParameterLayout() {
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> params;
    params.push_back(std::make_unique<AudioParameterFloat>("volume", "Volume", 0.f, 1.f, 0.5f));
    params.push_back(std::make_unique<AudioParameterFloat>("attack", "Attack", 0.f, 2.f, 0.01f));
    params.push_back(std::make_unique<AudioParameterFloat>("sustain", "Sustain", 0.f, 1.f, 0.5f));
    params.push_back(std::make_unique<AudioParameterFloat>("release", "Release", 0.f, 2.f, 0.3f));
    params.push_back(std::make_unique<AudioParameterFloat>("hp", "Highpass", 20.f, 1000.f, 20.f));
    params.push_back(std::make_unique<AudioParameterFloat>("lp", "Lowpass", 1000.f, 20000.f, 20000.f));
    params.push_back(std::make_unique<AudioParameterFloat>("delayMix", "Delay Mix", 0.f, 1.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("lfoRate", "LFO Rate", 0.f, 20.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("gateMode", "Gate Mode", 0.f, 7.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("spin", "Spin", 0.f, 3.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("chordMode", "Chord Mode", 0.f, 2.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("chordRoot", "Chord Root", 0.f, 11.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("autoFlick", "Auto Flick", 0.f, 1.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("sidechain", "Sidechain", 0.f, 1.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("gateOn", "Gate On", 0.f, 1.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("texturize", "Texturize", 0.f, 1.f, 0.f));
    params.push_back(std::make_unique<AudioParameterFloat>("vecX", "Vector X", 0.f, 1.f, 0.5f));
    params.push_back(std::make_unique<AudioParameterFloat>("vecY", "Vector Y", 0.f, 1.f, 0.5f));
    params.push_back(std::make_unique<AudioParameterFloat>("presetIndex", "Preset Index", 0.f, 99.f, 0.f));
    return { params.begin(), params.end() };
}

void PresetFlowDarkProcessor::noteOn(int /*note*/, float /*vel*/) {}
void PresetFlowDarkProcessor::noteOff(int /*note*/) {}
float PresetFlowDarkProcessor::renderOsc(int /*type*/, double /*phase*/) { return 0.f; }
