/*
  ==============================================================================
    PolyPulse Project
    File: MasterClock.h
    Tag: #CORE
  ==============================================================================
*/

#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <atomic>
#include <cmath>

class MasterClock {
public:
    MasterClock() { updateIncrement(); }

    void setSampleRate(double sr) { 
        sampleRate.store(sr); 
        updateIncrement(); 
    }
    
    void setBPM(double newBPM) { 
        bpm.store(newBPM); 
        updateIncrement(); 
    }
    
    void reset() { phase.store(0.0); }

    void syncToPosition(double ppqPosition) {
        double cycleBeats = 4.0; 
        phase.store(std::fmod(ppqPosition / cycleBeats, 1.0));
    }

    void advance() {
        double p = phase.load() + phaseIncrement.load();
        if (p >= 1.0) p -= 1.0;
        phase.store(p);
    }

    double getCurrentPhase() const { return phase.load(); }
    double getPhaseIncrement() const { return phaseIncrement.load(); }

private:
    std::atomic<double> sampleRate { 44100.0 };
    std::atomic<double> bpm { 120.0 };
    std::atomic<double> phase { 0.0 };
    std::atomic<double> phaseIncrement { 0.0 };

    void updateIncrement() {
        double barsPerSecond = bpm.load() / 240.0;
        phaseIncrement.store(barsPerSecond / sampleRate.load());
    }
};
