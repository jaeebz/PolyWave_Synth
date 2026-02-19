/*
  ==============================================================================
    PolyPulse Project
    File: PluginProcessor.cpp
    Tag: #CORE
  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

PolyPulseAudioProcessor::PolyPulseAudioProcessor()
     : AudioProcessor (BusesProperties()
                     .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                     .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                       ),
       apvts(*this, nullptr, "Parameters", createParameterLayout())
{
    layers[0].name = "Kernel";    layers[0].layerColor = juce::Colours::orange;
    layers[1].name = "Shadow";    layers[1].layerColor = juce::Colours::darkviolet;
    layers[2].name = "Pericarp";  layers[2].layerColor = juce::Colour::fromFloatRGBA(0.313f, 0.784f, 0.470f, 1.0f);
    layers[3].name = "Friction";  layers[3].layerColor = juce::Colours::white;
    activeNotes.reserve(1024);
}

PolyPulseAudioProcessor::~PolyPulseAudioProcessor() {}

const juce::String PolyPulseAudioProcessor::getName() const { return JucePlugin_Name; }
bool PolyPulseAudioProcessor::acceptsMidi() const { return true; }
bool PolyPulseAudioProcessor::producesMidi() const { return true; }
bool PolyPulseAudioProcessor::isMidiEffect() const { return false; }
double PolyPulseAudioProcessor::getTailLengthSeconds() const { return 0.0; }
int PolyPulseAudioProcessor::getNumPrograms() { return 1; }
int PolyPulseAudioProcessor::getCurrentProgram() { return 0; }
void PolyPulseAudioProcessor::setCurrentProgram (int index) { (void)index; }
const juce::String PolyPulseAudioProcessor::getProgramName (int index) { (void)index; return {}; }
void PolyPulseAudioProcessor::changeProgramName (int index, const juce::String& newName) { (void)index; (void)newName; }

juce::AudioProcessorValueTreeState::ParameterLayout PolyPulseAudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    params.push_back(std::make_unique<juce::AudioParameterChoice>("engine_mode", "Engine Mode", juce::StringArray{"GONG", "DRONE", "MIDI"}, 0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("master_vol", "MASTER VOL", 0.0f, 1.0f, 0.8f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("master_filter", "FILTER", -1.0f, 1.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterBool>("bpm_sync", "BPM Sync", true));
    params.push_back(std::make_unique<juce::AudioParameterInt>("active_layer", "Active Layer", 0, 3, 0));
    params.push_back(std::make_unique<juce::AudioParameterBool>("showGeom", "Show Geometry", true));
    params.push_back(std::make_unique<juce::AudioParameterBool>("showGhostGrid", "Show Ghost Grid", true));
    
    params.push_back(std::make_unique<juce::AudioParameterFloat>("visual_zoom", "Visual Zoom", 0.5f, 5.0f, 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("visual_offset_x", "Visual Offset X", -2.0f, 2.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("visual_offset_y", "Visual Offset Y", -2.0f, 2.0f, 0.0f));

    juce::StringArray lfoShapes{"Sine", "Triangle", "Saw", "Square", "S&H"};
    for (int i = 0; i < 4; ++i) {
        juce::String pref = "lfo" + juce::String(i) + "_";
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "rate", "LFO " + juce::String(i+1) + " Rate", 0.1f, 64.0f, 1.0f));
        params.push_back(std::make_unique<juce::AudioParameterChoice>(pref + "shape", "LFO " + juce::String(i+1) + " Shape", lfoShapes, 0));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "phase", "LFO " + juce::String(i+1) + " Phase", 0.0f, 360.0f, 0.0f));
    }

    for (int i = 0; i < 4; ++i) {
        juce::String pref = "layer" + juce::String(i) + "_";
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "target_sides", "Sides", 3.0f, 12.0f, 4.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "morph_duration", "Morph", 10.0f, 5000.0f, 500.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "orbital_velocity", "Speed", -10.0f, 10.0f, 1.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "pulse_warp", "Warp", 0.1f, 4.0f, 1.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "gravity", "Gravity", 0.0f, 1.0f, 0.0f));
        params.push_back(std::make_unique<juce::AudioParameterInt>(pref + "midi_note", "Note", 0, 127, 36 + i * 2));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "pitch", "Pitch", 0.0f, 127.0f, 60.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "decay", "Decay", 0.01f, 10.0f, 0.5f));
        params.push_back(std::make_unique<juce::AudioParameterInt>(pref + "density", "Density", 1, 512, 1));
        params.push_back(std::make_unique<juce::AudioParameterBool>(pref + "micro_mode", "Micro Mode", false));
        params.push_back(std::make_unique<juce::AudioParameterBool>(pref + "quantized_mode", "Quantized Mode", true));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(pref + "output_level", "LEVEL", 0.0f, 1.0f, 0.75f));

        juce::StringArray sources{"lfo0", "lfo1", "lfo2", "lfo3", "env0", "env1", "rnd0", "rnd1"};
        juce::StringArray targets{"target_sides", "morph_duration", "orbital_velocity", "pulse_warp", "gravity", "midi_note", "pitch", "decay", "density", "output_level"};
        for (const auto& s : sources) {
            for (const auto& t : targets) {
                juce::String pid = pref + "mod_" + s + "_to_" + t;
                params.push_back(std::make_unique<juce::AudioParameterFloat>(pid, pid, -1.0f, 1.0f, 0.0f));
            }
        }
    }

    return { params.begin(), params.end() };
}

void PolyPulseAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock) {
    masterClock.setSampleRate(sampleRate);
    for (int i = 0; i < 4; ++i) {
        layers[i].prepare(sampleRate);
        lfos[i].setSampleRate(sampleRate);
        smoothedSides[i].reset(sampleRate, 0.05);
        smoothedGravity[i].reset(sampleRate, 0.02);
        smoothedLevels[i].reset(sampleRate, 0.005);
    }
    vogelVoiceManager.prepare(sampleRate);
    masterVolSmoothed.reset(sampleRate, 0.05);
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = 2;
    masterFilter.prepare(spec);
    globalSampleCounter = 0;
}

void PolyPulseAudioProcessor::releaseResources() {}

bool PolyPulseAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const {
    return (layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono() || 
            layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo());
}

void PolyPulseAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    
    
    int numSamples = buffer.getNumSamples();
    (void)getSampleRate();
    double bpm = 120.0;
    bool sync = *apvts.getRawParameterValue("bpm_sync") > 0.5f;

    if (auto* playHead = getPlayHead()) {
        if (auto pos = playHead->getPosition()) {
            if (auto b = pos->getBpm()) bpm = *b;
            if (sync && pos->getIsPlaying()) { if (auto p = pos->getPpqPosition()) masterClock.syncToPosition(*p); }
        }
    }
    masterClock.setBPM(bpm);

    float modValues[8] = {0.0f};
    for (int i = 0; i < 4; ++i) {
        juce::String pref = "lfo" + juce::String(i) + "_";
        lfos[i].setRate(bpm, *apvts.getRawParameterValue(pref + "rate"));
        lfos[i].setWaveform((LFO::Waveform)(int)*apvts.getRawParameterValue(pref + "shape"));
        lfos[i].setPhaseOffset(*apvts.getRawParameterValue(pref + "phase"));
        modValues[i] = lfos[i].getCurrentValue();
    }
    modValues[4] = 0.5f; modValues[5] = 0.5f; modValues[6] = 0.5f; modValues[7] = 0.5f;

    int mode = (int)*apvts.getRawParameterValue("engine_mode");
    
    // Master Params
    masterVolSmoothed.setTargetValue(*apvts.getRawParameterValue("master_vol"));
    
    float filterVal = *apvts.getRawParameterValue("master_filter");
    float masterWarp = *apvts.getRawParameterValue("layer0_pulse_warp");
    float masterSpeed = *apvts.getRawParameterValue("layer0_orbital_velocity");
    float wobble = (masterWarp > 0.5f) ? (std::sin(globalSampleCounter * 0.001f * masterSpeed) * (masterWarp - 0.5f) * 0.2f) : 0.0f;
    filterVal = std::clamp(filterVal + wobble, -1.0f, 1.0f);

    if (filterVal >= 0.0f) {
        masterFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
        masterFilter.setCutoffFrequency(juce::jmap(std::pow(filterVal, 0.3f), 0.0f, 1.0f, 20000.0f, 200.0f));
    } else {
        masterFilter.setType(juce::dsp::StateVariableTPTFilterType::highpass);
        masterFilter.setCutoffFrequency(juce::jmap(1.0f - std::pow(std::abs(filterVal), 0.3f), 0.0f, 1.0f, 20.0f, 2000.0f));
    }

    std::array<VogelVoiceManager::LayerParams, 4> vogelLayerParams;
    std::array<float, 4> layerLevels;
    
    juce::StringArray modSources{"lfo0", "lfo1", "lfo2", "lfo3", "env0", "env1", "rnd0", "rnd1"};
    juce::StringArray modTargets{"target_sides", "morph_duration", "orbital_velocity", "pulse_warp", "gravity", "midi_note", "pitch", "decay", "density", "output_level"};

    for (int i = 0; i < 4; ++i) {
        juce::String pref = "layer" + juce::String(i) + "_";
        
        // Full Modulation Matrix Application
        auto getModded = [&](const juce::String& target, float baseVal, float range) {
            float totalMod = 0.0f;
            for (int s = 0; s < 8; ++s) {
                float depth = apvts.getRawParameterValue(pref + "mod_" + modSources[s] + "_to_" + target)->load();
                totalMod += modValues[s] * depth;
            }
            return baseVal + totalMod * range;
        };

        float sidesVal = getModded("target_sides", apvts.getRawParameterValue(pref + "target_sides")->load(), 8.0f);
        float gravityVal = getModded("gravity", apvts.getRawParameterValue(pref + "gravity")->load(), 1.0f);
        float levelVal = getModded("output_level", apvts.getRawParameterValue(pref + "output_level")->load(), 1.0f);
        float noteVal = getModded("midi_note", apvts.getRawParameterValue(pref + "midi_note")->load(), 127.0f);
        float decayVal = getModded("decay", apvts.getRawParameterValue(pref + "decay")->load(), 10.0f);
        float densityVal = getModded("density", apvts.getRawParameterValue(pref + "density")->load(), 512.0f);
        float warpVal = getModded("pulse_warp", apvts.getRawParameterValue(pref + "pulse_warp")->load(), 4.0f);
        float morphVal = getModded("morph_duration", apvts.getRawParameterValue(pref + "morph_duration")->load(), 5000.0f);

        smoothedSides[i].setTargetValue(sidesVal);
        smoothedGravity[i].setTargetValue(gravityVal);
        smoothedLevels[i].setTargetValue(levelVal);

        vogelLayerParams[i].divergence = juce::MathConstants<float>::twoPi / std::max(1.0f, smoothedSides[i].getNextValue());
        vogelLayerParams[i].gravity = smoothedGravity[i].getNextValue() * 3.0f;
        vogelLayerParams[i].scaling = juce::MidiMessage::getMidiNoteInHertz((int)std::clamp(noteVal, 0.0f, 127.0f));
        vogelLayerParams[i].density = std::clamp(densityVal, 1.0f, 512.0f) / 512.0f;
        vogelLayerParams[i].pulseWarp = std::clamp(warpVal, 0.1f, 4.0f);
        vogelLayerParams[i].decay = std::clamp(decayVal, 0.01f, 10.0f);
        vogelLayerParams[i].special = std::clamp(morphVal, 10.0f, 5000.0f) / 5000.0f;
        vogelLayerParams[i].active = true;
        layerLevels[i] = std::clamp(smoothedLevels[i].getNextValue(), 0.0f, 1.0f);

        float div = vogelLayerParams[i].divergence;
        if (i == 1) div *= -1.0f;
        layers[i].engine.setDivergence(div);
        layers[i].engine.setGravity(vogelLayerParams[i].gravity);
        
        float warpEffect = std::clamp(warpVal, 0.1f, 4.0f);
        layers[i].engine.process(std::pow(masterClock.getCurrentPhase(), (double)warpEffect));
    }

    
    // Update visualizer stream data
    activePartials.store(*apvts.getRawParameterValue("layer0_density") / 512.0f * 64.0f);
    if (manualTrigger.pending) currentNote.store(36 + (int)(manualTrigger.pitch * 60.0f));

    // Manual Triggering
    if (manualTrigger.pending) {
        // Map normalized manualTrigger.pitch to scaling freq
        float freq = 60.0f + (1.0f - manualTrigger.pitch) * 1940.0f;
        vogelLayerParams[0].scaling = freq; // Kernel follows click
        vogelVoiceManager.noteOn((int)apvts.getRawParameterValue("layer0_midi_note")->load(), vogelLayerParams[0].decay, manualTrigger.velocity);
        manualTrigger.pending = false;
    }

    // MIDI Triggering
    for (const auto metadata : midiMessages) {
        auto msg = metadata.getMessage();
        if (msg.isNoteOn()) vogelVoiceManager.noteOn(msg.getNoteNumber(), vogelLayerParams[0].decay, msg.getFloatVelocity());
        else if (msg.isNoteOff()) vogelVoiceManager.noteOff();
    }

    vogelVoiceManager.setDroneMode(mode == 1);
    vogelVoiceManager.setGongMode(mode == 0);
    vogelVoiceManager.bow(bowVelocity.load());
    vogelVoiceManager.updateSpiral(vogelLayerParams);
    vogelVoiceManager.process(buffer, layerLevels);

    // Apply Master FX
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    masterFilter.process(context);
    
    float mVol = masterVolSmoothed.getNextValue();
    auto* left = buffer.getWritePointer(0);
    auto* right = buffer.getWritePointer(1);
    for (int i = 0; i < numSamples; ++i) {
        left[i] = std::tanh(left[i] * mVol * 1.5f); // Master Limiter + slight gain push
        right[i] = std::tanh(right[i] * mVol * 1.5f);
    }

    for (int i = 0; i < numSamples; ++i) {
        masterClock.advance();
        for (int l = 0; l < 4; ++l) lfos[l].advance();
    }

    globalSampleCounter += (long long)numSamples;
}

bool PolyPulseAudioProcessor::hasEditor() const { return true; }
juce::AudioProcessorEditor* PolyPulseAudioProcessor::createEditor() { return new PolyPulseAudioProcessorEditor (*this); }

void PolyPulseAudioProcessor::getStateInformation (juce::MemoryBlock& destData) {
    auto state = apvts.copyState();
    auto xml = state.createXml();
    copyXmlToBinary (*xml, destData);
}

void PolyPulseAudioProcessor::setStateInformation (const void* data, int sizeInBytes) {
    auto xml = getXmlFromBinary (data, sizeInBytes);
    if (xml != nullptr && xml->hasTagName (apvts.state.getType())) {
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new PolyPulseAudioProcessor(); }

void PolyPulseAudioProcessor::triggerVogelNote(float pitch, float velocity) {
    manualTrigger = { pitch, velocity, true };
}

void PolyPulseAudioProcessor::setBowVelocity(float velocity) {
    bowVelocity.store(velocity);
}
