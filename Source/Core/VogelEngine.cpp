/*
  ==============================================================================
    PolyPulse Project
    File: VogelEngine.cpp
    Tag: #CORE
  ==============================================================================
*/

#include "VogelEngine.h"
#include <numbers>

PhaseLockedModulator::PhaseLockedModulator() {}
PhaseLockedModulator::~PhaseLockedModulator() {}
void PhaseLockedModulator::processTransition(std::array<VogelNode, 512>& nodes, float targetGeometry) {
    (void)nodes; (void)targetGeometry;
}

VogelEngine::VogelEngine() {
    for (int i = 0; i < maxNodes; ++i) nodes[i].index = i;
    calculateSpiral(0.0);
}

VogelEngine::~VogelEngine() {}

void VogelEngine::setScale(float newScale) {
    currentScale.store(newScale);
    calculateSpiral(0.0);
}

void VogelEngine::setOrbitalVelocity(float velocity) {
    orbitalVelocity.store(velocity);
}

const std::array<VogelNode, 512>& VogelEngine::getNodes() const { return nodes; }
std::array<VogelNode, 512>& VogelEngine::getNodesMutable() { return nodes; }

void VogelEngine::calculateSpiral(double currentPhase) {
    float scale = currentScale.load();
    float velocity = orbitalVelocity.load();
    double rotationOffset = currentPhase * 2.0 * std::numbers::pi * (double)velocity;

    for (int n = 0; n < maxNodes; ++n) {
        double n_dbl = (double)n;
        double r = (double)scale * std::pow(n_dbl + 1.0, 0.5 * (double)currentGravity.load());
        double theta = (n_dbl * (double)currentDivergence.load()) + rotationOffset;

        nodes[n].r = (float)r;
        nodes[n].theta = (float)theta;
        nodes[n].x = nodes[n].r * std::cos(nodes[n].theta);
        nodes[n].y = nodes[n].r * std::sin(nodes[n].theta);
        nodes[n].active = true;
    }
    plm.processTransition(nodes, 0.0f);
}

void VogelEngine::process(double currentPhase) {
    calculateSpiral(currentPhase);
}

void VogelEngine::updateNode(int index, double currentPhase) {
    if (index < 0 || index >= maxNodes) return;
    float scale = currentScale.load();
    float velocity = orbitalVelocity.load();
    double n_dbl = (double)index;
    double rotationOffset = currentPhase * 2.0 * std::numbers::pi * (double)velocity;
    
    nodes[index].r = scale * (float)std::pow(n_dbl + 1.0, 0.5 * (double)currentGravity.load());
    nodes[index].theta = (float)((n_dbl * (double)currentDivergence.load()) + rotationOffset);
    nodes[index].x = nodes[index].r * std::cos(nodes[index].theta);
    nodes[index].y = nodes[index].r * std::sin(nodes[index].theta);
}

void VogelEngine::setDivergence(float divergence) {
    currentDivergence.store(divergence);
}

void VogelEngine::setGravity(float gravity) {
    currentGravity.store(gravity);
}
