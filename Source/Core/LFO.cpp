/*
  ==============================================================================
    PolyPulse Project
    File: LFO.cpp
    Tag: #CORE
  ==============================================================================
*/

#include "LFO.h"
#include <cmath>

LFO::LFO() : rng(std::random_device{}()) {}
LFO::~LFO() {}

void LFO::setSampleRate(double sr) { sampleRate = sr; }

void LFO::setRate(double bpm, double division) {
    // division is number of cycles per beat (e.g. 1/4 note = 4 cycles per beat? No, 1 cycle per quarter)
    // Actually standard: 1/4 = 1 cycle per beat. 1/1 = 1 cycle per 4 beats.
    // Let division be: 1.0 (1/1), 4.0 (1/4), etc.
    // Frequency = (BPM / 60) * (division / 4.0) ? 
    // Standard DAW sync: Rate 1/4 means 1 cycle per beat.
    // Frequency = (BPM / 60.0) * (division / 4.0) assuming 1.0 is a whole note.
    double freq = (bpm / 60.0) * (division / 4.0);
    phaseDelta = freq / sampleRate;
}

void LFO::setWaveform(Waveform wave) { waveform = wave; }

void LFO::advance() {
    phase += phaseDelta;
    if (phase >= 1.0) phase -= 1.0;

    switch (waveform) {
        case Waveform::Sine:
            output = std::sin(2.0 * juce::MathConstants<double>::pi * phase);
            break;
        case Waveform::Triangle:
            output = 2.0f * std::abs(2.0f * (float)std::fmod(phase + phaseOffset, 1.0) - 1.0f) - 1.0f;
            break;
        case Waveform::Saw:
            output = 2.0f * (float)std::fmod(phase + phaseOffset, 1.0) - 1.0f;
            break;
        case Waveform::Square:
            output = std::fmod(phase + phaseOffset, 1.0) < 0.5 ? 1.0f : -1.0f;
            break;
        case Waveform::SampleHold:
            if (std::floor(phase * 2.0) != lastIntPhase) { // Sample twice per cycle for 50 0uty S&H feel or once?
                // Once per cycle is standard
                if (phase < phaseDelta) { 
                    lastSHValue = dist(rng);
                }
            }
            output = lastSHValue;
            break;
    }
}

float LFO::getNextSample() {
    advance();
    return output;
}

void LFO::setPhaseOffset(double offsetDeg) {
    phaseOffset = offsetDeg / 360.0;
}
