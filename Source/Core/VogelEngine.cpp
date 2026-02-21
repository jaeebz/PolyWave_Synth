/*
  ==============================================================================
    PolyPulse Project
    File: VogelEngine.cpp
    Tag: #CORE
  ==============================================================================
*/

#include "VogelEngine.h"
#include <numbers>

VogelEngine::VogelEngine() {
    for (int b = 0; b < 2; ++b) {
        for (int i = 0; i < maxNodes; ++i) nodes[b][i].index = i;
    }
    calculateSpiral(0.0);
}

VogelEngine::~VogelEngine() {}

void VogelEngine::setScale(float newScale) { currentScale.store(newScale); }
void VogelEngine::setOrbitalVelocity(float velocity) { orbitalVelocity.store(velocity); }
void VogelEngine::setDivergence(float divergence) { currentDivergence.store(divergence); }
void VogelEngine::setGravity(float gravity) { currentGravity.store(gravity); }

void VogelEngine::calculateSpiral(double currentPhase) {
    float scale = currentScale.load();
    float velocity = orbitalVelocity.load();
    float divergence = currentDivergence.load();
    float gravity = currentGravity.load();
    double rotationOffset = currentPhase * 2.0 * std::numbers::pi * (double)velocity;

    int writeBuffer = 1 - activeBuffer.load();
    auto& targetNodes = nodes[writeBuffer];

    for (int n = 0; n < maxNodes; ++n) {
        double n_dbl = (double)n;
        // Phyllotaxis formula with gravity warp
        // r = scale * (n+1)^(0.5 * gravity)
        double r = (double)scale * std::pow(n_dbl + 1.0, 0.5 * (double)gravity);
        double theta = (n_dbl * (double)divergence) + rotationOffset;

        targetNodes[n].r = (float)r;
        targetNodes[n].theta = (float)theta;
        targetNodes[n].x = (float)(r * std::cos(theta));
        targetNodes[n].y = (float)(r * std::sin(theta));
        targetNodes[n].active = true;
    }
    
    activeBuffer.store(writeBuffer);
}

void VogelEngine::process(double currentPhase) {
    calculateSpiral(currentPhase);
}
