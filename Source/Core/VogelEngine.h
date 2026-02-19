/*
  ==============================================================================
    PolyPulse Project
    File: VogelEngine.h
    Tag: #CORE
  ==============================================================================
*/

#pragma once

#include <vector>
#include <array>
#include <cmath>
#include <atomic>

struct VogelNode {
    int index = 0;
    float r = 0.0f;       
    float theta = 0.0f;   
    float x = 0.0f;       
    float y = 0.0f;       
    bool active = false;
    long long lastTriggerTime = 0; 
};

class PhaseLockedModulator {
public:
    PhaseLockedModulator();
    ~PhaseLockedModulator();
    void processTransition(std::array<VogelNode, 512>& nodes, float targetGeometry);
private:
    float transitionProgress = 0.0f;
    bool isTransitioning = false;
};

class VogelEngine {
public:
    VogelEngine();
    ~VogelEngine();

    void calculateSpiral(double currentPhase = 0.0);
    void process(double currentPhase);

    void setScale(float newScale);
    void setOrbitalVelocity(float velocity);
    void setDivergence(float divergence);
    void setGravity(float gravity);
    
    const std::array<VogelNode, 512>& getNodes() const;
    std::array<VogelNode, 512>& getNodesMutable();

private:
    static constexpr int maxNodes = 512;
    static constexpr double goldenAngle = 2.39996322972865332; 

    std::array<VogelNode, 512> nodes;
    std::atomic<float> currentScale { 1.0f };
    std::atomic<float> orbitalVelocity { 1.0f };
    std::atomic<float> currentDivergence { 2.39996323f };
    std::atomic<float> currentGravity { 1.0f };

    PhaseLockedModulator plm;
    void updateNode(int index, double currentPhase);
};
