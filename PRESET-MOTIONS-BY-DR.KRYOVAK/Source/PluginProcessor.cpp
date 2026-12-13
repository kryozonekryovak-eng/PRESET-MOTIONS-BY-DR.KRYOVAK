#include "PluginProcessor.h"
#include "DarkTrapPresets.h"

PresetFlowDarkProcessor::PresetFlowDarkProcessor()
    : AudioProcessor(BusesProperties(),
                     juce::AudioProcessor::BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                                      .withOutput("Output", juce::AudioChannelSet::stereo(), true))
    , apvts(*this, nullptr, juce::Identifier("PresetFlowDark"), createParameterLayout())
{
    apvts.state.setValueNotifyingHost(juce::Identifier("presetIndex"), 0);
}

void PresetFlowDarkProcessor::prepareToPlay(double sampleRate, int /*samplesPerBlock*/) {
    currentSampleRate = sampleRate;
    for (auto& v : voices) {
        v.phaseA = 0.0; v.phaseB = 0.0; v.phaseC = 0.0; v.phaseD = 0.0;
        v.phaseSub = 0.0; v.phaseFm = 0.0; v.envTime = 0.0;
    }
    hpFilterL.reset(); hpFilterR.reset();
    lpFilterL.reset(); lpFilterR.reset();
    juce::dsp::ProcessSpec spec{ sampleRate, (juce::uint32)512, 2 };
    hpFilterL.prepare(spec); hpFilterR.prepare(spec);
    lpFilterL.prepare(spec); lpFilterR.prepare(spec);
    delayBufL.assign(44100, 0.f); delayBufR.assign(44100, 0.f);
    delayWritePos = 0;
}

void PresetFlowDarkProcessor::releaseResources() {}

bool PresetFlowDarkProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return layouts.getMainInputBusSet().getChannelCount(0) <= 2 &&
           layouts.getMainOutputBusSet().getChannelCount(0) <= 2;
}

void PresetFlowDarkProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = buffer.getNumChannels();
    auto totalNumOutputChannels = buffer.getNumChannels();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    auto numSamples = buffer.getNumSamples();

    // render voices
    for (int v = 0; v < kNumVoices; ++v) {
        if (!voices[v].active) continue;
        auto& voice = voices[v];
        for (int s = 0; s < numSamples; ++s) {
            float sample = 0.f;
            sample += 0.25f * (float)std::sin(voice.phaseA);
            sample += 0.25f * (float)std::sin(voice.phaseB);
            sample += 0.25f * (float)std::sin(voice.phaseC);
            sample += 0.25f * (float)std::sin(voice.phaseD);
            voice.phaseA += 0.01; voice.phaseB += 0.011; voice.phaseC += 0.012; voice.phaseD += 0.013;
            buffer.addSample(0, s, sample * 0.25f);
            buffer.addSample(1, s, sample * 0.25f);
        }
    }

    // simple rms tracking
    float rms = 0.f;
    for (int ch = 0; ch < totalNumOutputChannels; ++ch) {
        const float* data = buffer.getReadPointer(ch);
        for (int s = 0; s < numSamples; ++s) rms += data[s] * data[s];
    }
    rms = std::sqrt(rms / (numSamples * totalNumOutputChannels));
    currentRmsLevel.store(rms);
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
    juce::MemoryOutputStream stream(destData, false);
    stream.writeInt(currentPresetIndex.load());
}

void PresetFlowDarkProcessor::setStateInformation(const void* data, int sizeInBytes) {
    juce::MemoryInputStream stream(data, (size_t)sizeInBytes, false);
    if (stream.getTotalLength() >= 4)
        currentPresetIndex.store(stream.readInt());
}

juce::AudioProcessorValueTreeState::ParameterLayout PresetFlowDarkProcessor::createParameterLayout() {
    using namespace juce;
    ParameterLayout layout;
    layout.add(std::make_unique<AudioParameterFloat>("volume", "Volume", 0.f, 1.f, 0.5f));
    layout.add(std::make_unique<AudioParameterFloat>("attack", "Attack", 0.f, 2.f, 0.01f));
    layout.add(std::make_unique<AudioParameterFloat>("sustain", "Sustain", 0.f, 1.f, 0.5f));
    layout.add(std::make_unique<AudioParameterFloat>("release", "Release", 0.f, 2.f, 0.3f));
    layout.add(std::make_unique<AudioParameterFloat>("hp", "Highpass", 20.f, 1000.f, 20.f));
    layout.add(std::make_unique<AudioParameterFloat>("lp", "Lowpass", 1000.f, 20000.f, 20000.f));
    layout.add(std::make_unique<AudioParameterFloat>("delayMix", "Delay Mix", 0.f, 1.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("lfoRate", "LFO Rate", 0.f, 20.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("gateMode", "Gate Mode", 0.f, 7.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("spin", "Spin", 0.f, 3.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("chordMode", "Chord Mode", 0.f, 2.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("chordRoot", "Chord Root", 0.f, 11.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("autoFlick", "Auto Flick", 0.f, 1.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("sidechain", "Sidechain", 0.f, 1.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("gateOn", "Gate On", 0.f, 1.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("texturize", "Texturize", 0.f, 1.f, 0.f));
    layout.add(std::make_unique<AudioParameterFloat>("vecX", "Vector X", 0.f, 1.f, 0.5f));
    layout.add(std::make_unique<AudioParameterFloat>("vecY", "Vector Y", 0.f, 1.f, 0.5f));
    return layout;
}

void PresetFlowDarkProcessor::noteOn(int /*note*/, float /*vel*/) {}
void PresetFlowDarkProcessor::noteOff(int /*note*/) {}
float PresetFlowDarkProcessor::renderOsc(int /*type*/, double /*phase*/) { return 0.f; }
