/*
  ==============================================================================
    PolyPulse Project
    File: GeometricQuantizer.h
    Tag: #CORE
  ==============================================================================
*/

#pragma once

#include "VogelEngine.h"
#include <atomic>
#include <vector>
#include <random>

class GeometricQuantizer {
public:
    struct TriggerEvent {
        int sampleOffset;
        float velocity;
        int noteNumber;
    };

    GeometricQuantizer();
    ~GeometricQuantizer();

    void setTargetSides(float sides);
    void setMorphDuration(float ms, double sampleRate);
    void setQuantizationAmount(float amount);
    void setHysteresis(int samples);
    void setGravity(float gravity);
    void setDensity(int density);

    // Modulation Offsets
    void setWarpOffset(float offset);
    void setSidesOffset(float offset);
    void setDensityOffset(float offset);
    void setPitchOffset(float offset);
    void setDecayOffset(float offset);
    void setMorphOffset(float offset);
    void setSpeedOffset(float offset);
    void setGravityOffset(float offset);
    void setNoteOffset(float offset);

    float getCurrentSides() const { return currentSidesVisible.load(); }
    int getDensity() const { return currentDensity.load(); }
    
    // Modulated Values for Visualizer (Unified Scaling)
    float getModulatedSides() const { return currentSidesVisible.load() + momentarySidesOffset.load(); }
    float getModulatedDensity() const { return (float)currentDensity.load() + momentaryDensityOffset.load(); }

    float getWarpOffset() const { return momentaryWarpOffset.load(); }
    float getSidesOffset() const { return momentarySidesOffset.load(); }
    float getDensityOffset() const { return momentaryDensityOffset.load(); }
    float getPitchOffset() const { return momentaryPitchOffset.load(); }
    float getDecayOffset() const { return momentaryDecayOffset.load(); }
    float getMorphOffset() const { return momentaryMorphOffset.load(); }
    float getSpeedOffset() const { return momentarySpeedOffset.load(); }
    float getGravityOffset() const { return momentaryGravityOffset.load(); }
    float getNoteOffset() const { return momentaryNoteOffset.load(); }
    
    std::vector<TriggerEvent> predictNodeTriggers(
        VogelNode& node, 
        double startPhase, 
        double phaseIncrement, 
        int numSamples, 
        long long currentSampleTime
    );

    bool checkIntersection(VogelNode& node, float currentPhase);
    void snapNodePosition(VogelNode& node);

private:
    std::atomic<float> targetSides { 4.0f };
    float currentSides { 4.0f }; 
    std::atomic<float> currentSidesVisible { 4.0f };
    
    std::atomic<float> quantAmount { 1.0f };
    std::atomic<int> debounceSamples { 4410 };
    std::atomic<float> gravityAmount { 0.0f };
    std::atomic<int> currentDensity { 512 };

    // Modulation States
    std::atomic<float> momentaryWarpOffset { 0.0f };
    std::atomic<float> momentarySidesOffset { 0.0f };
    std::atomic<float> momentaryDensityOffset { 0.0f };
    std::atomic<float> momentaryPitchOffset { 0.0f };
    std::atomic<float> momentaryDecayOffset { 0.0f };
    std::atomic<float> momentaryMorphOffset { 0.0f };
    std::atomic<float> momentarySpeedOffset { 0.0f };
    std::atomic<float> momentaryGravityOffset { 0.0f };
    std::atomic<float> momentaryNoteOffset { 0.0f };
    
    float morphStepSize { 0.0f };

    std::mt19937 rng;
    std::uniform_real_distribution<float> dist { -1.0f, 1.0f };

    void updateMorph(int numSamples);
};
