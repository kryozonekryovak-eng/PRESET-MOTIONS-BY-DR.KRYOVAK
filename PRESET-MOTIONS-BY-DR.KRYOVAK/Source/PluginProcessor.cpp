#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

static constexpr double kTwoPi = 6.28318530717958647692;

PresetFlowDarkProcessor::PresetFlowDarkProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMS", createParameterLayout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout PresetFlowDarkProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    params.push_back(std::make_unique<juce::AudioParameterFloat>("volume", "Master", 0.0f, 1.0f, 0.78f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("attack", "Attack", 0.004f, 0.8f, 0.03f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("sustain", "Sustain", 0.05f, 1.0f, 0.65f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("release", "Release", 0.05f, 2.0f, 0.45f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("vecX", "Vector X", 0.0f, 1.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("vecY", "Vector Y", 0.0f, 1.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("hp", "Highpass", 20.0f, 4000.0f, 40.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lp", "Lowpass", 200.0f, 16000.0f, 8500.0f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("lfoRate", "LFO Rate", juce::StringArray{"1/1", "1/2", "1/4", "1/8", "1/16", "1/32"}, 2));
    params.push_back(std::make_unique<juce::AudioParameterBool>("autoFlick", "Auto-Flick", true));
    params.push_back(std::make_unique<juce::AudioParameterBool>("sidechain", "Sidechain", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("scDepth", "Sidechain Duck", 0.0f, 0.95f, 0.80f));
    params.push_back(std::make_unique<juce::AudioParameterBool>("gateOn", "Gate On", false));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("gateMode", "Gate FX", juce::StringArray{"BOUNCY", "RHYTHMIC", "ARP", "PITCH DN", "PITCH UP", "STUTTER", "GLITCH HOP", "OCT JUMP"}, 0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("delayMix", "Ping Pong Delay", 0.0f, 0.85f, 0.28f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("spin", "Spin", juce::StringArray{"OFF", "SLOW", "MED", "FAST"}, 0));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("chordMode", "Chord Mode", juce::StringArray{"PRESET", "MIN", "MAJ"}, 1));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("chordRoot", "Chord Root", juce::StringArray{"A", "A#", "B", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#"}, 3));
    params.push_back(std::make_unique<juce::AudioParameterBool>("texturize", "Texturize Chords", true));
    return { params.begin(), params.end() };
}

void PresetFlowDarkProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32>(samplesPerBlock), 1 };
    hpFilterL.prepare(spec);
    hpFilterR.prepare(spec);
    hpFilterL.setType(juce::dsp::StateVariableTPTFilterType::highpass);
    hpFilterR.setType(juce::dsp::StateVariableTPTFilterType::highpass);

    lpFilterL.prepare(spec);
    lpFilterR.prepare(spec);
    lpFilterL.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
    lpFilterR.setType(juce::dsp::StateVariableTPTFilterType::lowpass);

    int maxDelay = static_cast<int>(sampleRate * 2.0);
    delayBufL.assign(maxDelay, 0.0f);
    delayBufR.assign(maxDelay, 0.0f);
    delayWritePos = 0;
}

void PresetFlowDarkProcessor::releaseResources() {}

bool PresetFlowDarkProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void PresetFlowDarkProcessor::setCurrentProgram(int index) {
    const auto& list = getDarkTrapPresets();
    currentPresetIndex.store(juce::jlimit(0, static_cast<int>(list.size()) - 1, index));
}

const juce::String PresetFlowDarkProcessor::getProgramName(int index) {
    const auto& list = getDarkTrapPresets();
    if (index >= 0 && index < static_cast<int>(list.size()))
        return list[index].id + " - " + list[index].name;
    return {};
}

void PresetFlowDarkProcessor::noteOn(int note, float vel) {
    for (auto& v : voices) {
        if (!v.active) {
            v.active = true;
            v.midiNote = note;
            v.velocity = vel;
            v.envTime = 0.0;
            v.releasing = false;
            v.phaseA = v.phaseB = v.phaseC = v.phaseD = v.phaseSub = v.phaseFm = 0.0;
            return;
        }
    }
    voices[0].active = true;
    voices[0].midiNote = note;
    voices[0].velocity = vel;
    voices[0].envTime = 0.0;
    voices[0].releasing = false;
}

void PresetFlowDarkProcessor::noteOff(int note) {
    for (auto& v : voices) {
        if (v.active && v.midiNote == note && !v.releasing) {
            v.releasing = true;
            v.releaseTime = 0.0;
            v.releaseStartVal = 1.0;
        }
    }
}

float PresetFlowDarkProcessor::renderOsc(int type, double phase) {
    double p = phase - std::floor(phase);
    switch (type) {
        case 0: return static_cast<float>(2.0 * p - 1.0);
        case 1: return p < 0.5 ? 1.0f : -1.0f;
        case 2: return static_cast<float>(1.0 - 4.0 * std::abs(p - 0.5));
        default: return static_cast<float>(std::sin(p * kTwoPi));
    }
}

void PresetFlowDarkProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    buffer.clear();

    for (const auto metadata : midiMessages) {
        auto msg = metadata.getMessage();
        if (msg.isNoteOn()) noteOn(msg.getNoteNumber(), msg.getFloatVelocity());
        else if (msg.isNoteOff()) noteOff(msg.getNoteNumber());
    }

    const float masterVol = apvts.getRawParameterValue("volume")->load();
    const float atk = apvts.getRawParameterValue("attack")->load();
    const float sus = apvts.getRawParameterValue("sustain")->load();
    const float rel = apvts.getRawParameterValue("release")->load();
    const float vx = apvts.getRawParameterValue("vecX")->load();
    const float vy = apvts.getRawParameterValue("vecY")->load();
    const float hpFreq = apvts.getRawParameterValue("hp")->load();
    const float lpFreq = apvts.getRawParameterValue("lp")->load();
    const int lfoIdx = static_cast<int>(apvts.getRawParameterValue("lfoRate")->load());
    const bool autoFlick = apvts.getRawParameterValue("autoFlick")->load() > 0.5f;
    const bool scOn = apvts.getRawParameterValue("sidechain")->load() > 0.5f;
    const float scDepth = apvts.getRawParameterValue("scDepth")->load();
    const bool gateOn = apvts.getRawParameterValue("gateOn")->load() > 0.5f;
    const int gateMode = static_cast<int>(apvts.getRawParameterValue("gateMode")->load());
    const float delayMix = apvts.getRawParameterValue("delayMix")->load();
    const int spinIdx = static_cast<int>(apvts.getRawParameterValue("spin")->load());

    const auto& presets = getDarkTrapPresets();
    const auto& preset = presets[currentPresetIndex.load()];

    hpFilterL.setCutoffFrequency(hpFreq);
    hpFilterR.setCutoffFrequency(hpFreq);
    lpFilterL.setCutoffFrequency(std::min(lpFreq, preset.cutoff));
    lpFilterR.setCutoffFrequency(std::min(lpFreq, preset.cutoff));

    static constexpr double kBeats[] = { 4.0, 2.0, 1.0, 0.5, 0.25, 0.125 };
    double bpm = 140.0;
    if (auto* ph = getPlayHead()) {
        if (auto pos = ph->getPosition()) {
            if (pos->getBpm().hasValue()) bpm = *pos->getBpm();
        }
    }
    const double stepSamples = (60.0 / bpm) * kBeats[juce::jlimit(0, 5, lfoIdx)] * currentSampleRate;
    const double spinHz = spinIdx == 1 ? 0.35 : (spinIdx == 2 ? 1.15 : (spinIdx == 3 ? 2.8 : 0.0));

    const float wA = (1.0f - vx) * (1.0f - vy);
    const float wB = vx * (1.0f - vy);
    const float wC = (1.0f - vx) * vy;
    const float wD = vx * vy;

    auto* outL = buffer.getWritePointer(0);
    auto* outR = buffer.getWritePointer(1);
    const int numSamples = buffer.getNumSamples();
    const int delayLen = static_cast<int>(delayBufL.size());
    const int dSamplesL = static_cast<int>((60.0 / bpm) * 0.75 * currentSampleRate) % delayLen;
    const int dSamplesR = static_cast<int>((60.0 / bpm) * 0.375 * currentSampleRate) % delayLen;

    float rmsAcc = 0.0f;

    for (int i = 0; i < numSamples; ++i) {
        stepSampleCounter += 1.0;
        if (stepSampleCounter >= stepSamples) {
            stepSampleCounter -= stepSamples;
            stepIndex++;
            if (autoFlick) {
                setCurrentProgram((currentPresetIndex.load() + 1) % static_cast<int>(presets.size()));
            }
        }
        const float stepPhase = static_cast<float>(stepSampleCounter / stepSamples);

        float sample = 0.0f;
        for (auto& v : voices) {
            if (!v.active) continue;

            double env = 1.0;
            if (!v.releasing) {
                env = v.envTime < atk ? (v.envTime / atk) : juce::jmax(static_cast<double>(sus), 1.0 - (v.envTime - atk) * 0.5);
                v.envTime += 1.0 / currentSampleRate;
            } else {
                env = v.releaseStartVal * std::max(0.0, 1.0 - (v.releaseTime / rel));
                v.releaseTime += 1.0 / currentSampleRate;
                if (v.releaseTime >= rel) { v.active = false; continue; }
            }

            double freq = 440.0 * std::pow(2.0, (v.midiNote - 69) / 12.0);
            if (gateOn) {
                if (gateMode == 3) freq *= std::pow(0.5, stepPhase);
                else if (gateMode == 4) freq *= std::pow(2.0, stepPhase);
                else if (gateMode == 7) {
                    int base = v.midiNote % 12;
                    freq = stepPhase < 0.5f ? 440.0 * std::pow(2.0, (base + 24 - 69) / 12.0)
                                            : 440.0 * std::pow(2.0, (base + 60 - 69) / 12.0);
                }
            }
            const double inc = freq / currentSampleRate;
  v.phaseA += inc; v.phaseB += inc * 1.005; v.phaseC += inc * 0.995; v.phaseD += inc * 2.0;
           float mix = wA * renderOsc(preset.waveform, v.phaseA)
                      + wB * renderOsc(2, v.phaseB)
                      + wC * renderOsc(1, v.phaseC) * 0.7f
                      + wD * renderOsc(3, v.phaseD) * 0.8f;
              sample += mix * static_cast<float>(env) * v.velocity * 0.25f;
        }

        float ampMod = 1.0f;
        if (gateOn) {
            if (gateMode == 5) ampMod = (std::fmod(stepPhase * 4.0f, 1.0f) < 0.55f) ? 1.0f : 0.02f;
            else if (gateMode == 6) ampMod = (stepPhase < 0.25f || (stepPhase > 0.45f && stepPhase < 0.65f) || stepPhase > 0.8f) ? 1.0f : 0.02f;
            else if (gateMode == 1) ampMod = (stepPhase < 0.35f || (stepPhase > 0.5f && stepPhase < 0.85f)) ? 1.0f : 0.02f;
            else ampMod = stepPhase < 0.55f ? 1.0f : 0.02f;
        } else if (scOn) {
            float duck = 1.0f - scDepth;
            ampMod = duck + (1.0f - duck) * std::min(1.0f, stepPhase * 1.4f);
        }

        float filteredL = lpFilterL.processSample(0, hpFilterL.processSample(0, sample * ampMod));
        float filteredR = lpFilterR.processSample(0, hpFilterR.processSample(0, sample * ampMod));

        float pan = 0.0f;
        if (spinHz > 0.0) {
            pan = static_cast<float>(std::sin(spinPhase * kTwoPi)) * 0.85f;
            spinPhase += spinHz / currentSampleRate;
        }
        float dryL = filteredL * (1.0f - std::max(0.0f, pan));
        float dryR = filteredR * (1.0f + std::min(0.0f, pan));

        int rPosL = (delayWritePos - dSamplesL + delayLen) % delayLen;
        int rPosR = (delayWritePos - dSamplesR + delayLen) % delayLen;
        float dL = delayBufL[rPosL];
        float dR = delayBufR[rPosR];
        delayBufL[delayWritePos] = dryL + dR * 0.38f;
        delayBufR[delayWritePos] = dryR + dL * 0.38f;
        delayWritePos = (delayWritePos + 1) % delayLen;

        outL[i] = (dryL + dL * delayMix) * masterVol;
        outR[i] = (dryR + dR * delayMix) * masterVol;
        rmsAcc += outL[i] * outL[i] + outR[i] * outR[i];
    }

    currentRmsLevel.store(std::sqrt(rmsAcc / (numSamples * 2.0f)));
}

void PresetFlowDarkProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void PresetFlowDarkProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState && xmlState->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessorEditor* PresetFlowDarkProcessor::createEditor() {
    return new PresetFlowDarkEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new PresetFlowDarkProcessor();
}
