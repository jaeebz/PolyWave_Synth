/*
  ==============================================================================
    PolyPulse Project
    File: PluginProcessor.h
    Tag: #CORE
  ==============================================================================
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "Core/SpiralLayer.h"
#include "Core/MasterClock.h"
#include "Core/LFO.h"
#include "DSP/VogelVoiceManager.h"
#include <vector>
#include <array>

class PolyPulseAudioProcessor : public juce::AudioProcessor {
public:
    PolyPulseAudioProcessor();
    ~PolyPulseAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int size) override;
    void triggerVogelNote(float pitch, float velocity);
    void setBowVelocity(float velocity);

    std::atomic<float> activePartials { 64.0f };
    std::atomic<int> currentNote { 60 };

    std::array<SpiralLayer, 4>& getLayers() { return layers; }
    std::array<LFO, 4>& getLFOs() { return lfos; }
    
    long long getGlobalSampleCounter() const { return globalSampleCounter; }
    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    VogelVoiceManager& getVogelVoiceManager() { return vogelVoiceManager; }

private:
    juce::StringArray modSources; 
    juce::StringArray modTargets; 
    std::array<juce::String, 4> layerPrefixes;    std::array<SpiralLayer, 4> layers;
    std::array<LFO, 4> lfos; 
    MasterClock masterClock;
    VogelVoiceManager vogelVoiceManager;
    std::atomic<long long> globalSampleCounter { 0 };

    struct PendingNote {
        int noteNumber;
        int midiChannel;
        int remainingSamples;
    };
    std::vector<PendingNote> activeNotes;

    std::array<juce::LinearSmoothedValue<float>, 4> smoothedSides;
    std::array<juce::LinearSmoothedValue<float>, 4> smoothedGravity;
    std::array<juce::LinearSmoothedValue<float>, 4> smoothedLevels;
    juce::LinearSmoothedValue<float> masterVolSmoothed;
    juce::dsp::StateVariableTPTFilter<float> masterFilter;
    struct VogelTrigger { std::atomic<float> pitch { 0.0f }; std::atomic<float> velocity { 0.0f }; std::atomic<bool> pending { false }; };
    VogelTrigger manualTrigger;
    
    std::atomic<float> bowVelocity { 0.0f };
    juce::AudioProcessorValueTreeState apvts;
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PolyPulseAudioProcessor)
};
