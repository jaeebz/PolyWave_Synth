/*
  ==============================================================================
    PolyPulse Project
    File: SpiralLayer.h
    Tag: #CORE
  ==============================================================================
*/

#pragma once

#include "VogelEngine.h"
#include "GeometricQuantizer.h"
#include <juce_graphics/juce_graphics.h>
#include <juce_audio_basics/juce_audio_basics.h>

class WavetableOscillator {
public:
    WavetableOscillator() {}
    
    void setup(int size) {
        table.setSize(1, size + 1);
        auto* samples = table.getWritePointer(0);
        for (int i = 0; i < size; ++i)
            samples[i] = std::sin(2.0 * juce::MathConstants<double>::pi * i / size);
        samples[size] = samples[0]; 
    }

    void setFrequency(float frequency, float sampleRate) {
        auto tableSize = table.getNumSamples() - 1;
        phaseDelta = frequency * (double)tableSize / (double)sampleRate;
    }

    float getNextSample() {
        auto tableSize = table.getNumSamples() - 1;
        auto index0 = (int)phase;
        auto index1 = index0 + 1;
        auto frac = (float)(phase - (double)index0);
        
        auto* samples = table.getReadPointer(0);
        float s0 = samples[index0];
        float s1 = samples[index1];
        float sample = s0 + frac * (s1 - s0);
        
        phase += phaseDelta;
        while (phase >= (double)tableSize) phase -= (double)tableSize;
        
        return sample;
    }

private:
    juce::AudioBuffer<float> table;
    double phase = 0.0;
    double phaseDelta = 0.0;
};

struct SpiralLayer {
    VogelEngine engine;
    GeometricQuantizer quantizer;
    
    int midiNote = 36;
    int midiChannel = 1;
    juce::Colour layerColor = juce::Colours::cyan;
    juce::String name = "Layer";
    bool active = true;

    WavetableOscillator osc;
    juce::ADSR envelope;
    double currentSampleRate = 44100.0;

    void prepare(double sampleRate) {
        currentSampleRate = sampleRate;
        osc.setup(2048);
        envelope.setSampleRate(sampleRate);
        juce::ADSR::Parameters params;
        params.attack = 0.002f;
        params.decay = 0.1f;
        params.sustain = 0.0f;
        params.release = 0.1f;
        envelope.setParameters(params);
    }

    void trigger(float freq, float decay) {
        osc.setFrequency(freq, (float)currentSampleRate);
        juce::ADSR::Parameters params = envelope.getParameters();
        params.decay = decay;
        params.release = decay;
        envelope.setParameters(params);
        envelope.noteOn();
    }

    float processAudio() {
        if (!envelope.isActive()) return 0.0f;
        return osc.getNextSample() * envelope.getNextSample();
    }
};
