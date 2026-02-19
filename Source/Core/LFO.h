/*
  ==============================================================================
    PolyPulse Project
    File: LFO.h
    Tag: #CORE
  ==============================================================================
*/

#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <random>

class LFO {
public:
    enum class Waveform { Sine, Triangle, Saw, Square, SampleHold };

    LFO();
    ~LFO();

    void setSampleRate(double sr);
    void setRate(double bpm, double division); // division: 1.0 = 1/1, 4.0 = 1/4, etc.
    void setWaveform(Waveform wave);
    void setPhaseOffset(double offsetDeg);
    
    void advance();
    float getNextSample();
    float getCurrentValue() const { return output; }

private:
    double sampleRate = 44100.0;
    double phase = 0.0;
    double phaseDelta = 0.0;
    double phaseOffset = 0.0;
    float output = 0.0;
    Waveform waveform = Waveform::Sine;

    // S&H logic
    std::mt19937 rng;
    std::uniform_real_distribution<float> dist { -1.0f, 1.0f };
    float lastSHValue = 0.0f;
    double lastIntPhase = -1.0;
};
