/*
  ==============================================================================
    PolyPulse Project
    File: GeometricQuantizer.cpp
    Tag: #CORE
  ==============================================================================
*/

#include "GeometricQuantizer.h"
#include <numbers>
#include <cmath>
#include <algorithm>

GeometricQuantizer::GeometricQuantizer() : rng(std::random_device{}()) {}
GeometricQuantizer::~GeometricQuantizer() {}

void GeometricQuantizer::setTargetSides(float sides) { targetSides.store(std::max(2.0f, sides)); }
void GeometricQuantizer::setMorphDuration(float ms, double sampleRate) {
    if (ms <= 0.0f) morphStepSize = 1.0f;
    else morphStepSize = 1.0f / ((ms * 0.001f) * (float)sampleRate);
}
void GeometricQuantizer::setQuantizationAmount(float amount) { quantAmount.store(amount); }
void GeometricQuantizer::setHysteresis(int samples) { debounceSamples.store(samples); }
void GeometricQuantizer::setGravity(float gravity) { gravityAmount.store(gravity); }
void GeometricQuantizer::setWarpOffset(float offset) { momentaryWarpOffset.store(offset); }
void GeometricQuantizer::setSidesOffset(float offset) { momentarySidesOffset.store(offset); }
void GeometricQuantizer::setDensityOffset(float offset) { momentaryDensityOffset.store(offset); }
void GeometricQuantizer::setPitchOffset(float offset) { momentaryPitchOffset.store(offset); }
void GeometricQuantizer::setDecayOffset(float offset) { momentaryDecayOffset.store(offset); }
void GeometricQuantizer::setDensity(int density) { currentDensity.store(density); }

void GeometricQuantizer::updateMorph(int numSamples) {
    float target = targetSides.load(std::memory_order_relaxed);
    float diff = target - currentSides;
    if (std::abs(diff) < 0.0001f) {
        currentSides = target;
    } else {
        float step = morphStepSize * (float)numSamples;
        if (std::abs(diff) <= step) currentSides = target;
        else currentSides += (diff > 0 ? step : -step);
    }
    currentSidesVisible.store(currentSides);
}

std::vector<GeometricQuantizer::TriggerEvent> GeometricQuantizer::predictNodeTriggers(
    VogelNode& node, 
    double startPhase, 
    double phaseIncrement, 
    int numSamples, 
    long long currentSampleTime
) {
    // Use the modulated density (float) for smoother transitions
    float modulatedDensity = getModulatedDensity();
    if ((float)node.index >= modulatedDensity) return {};

    updateMorph(numSamples);
    std::vector<GeometricQuantizer::TriggerEvent> events;
    float sides = currentSides + momentarySidesOffset.load(std::memory_order_relaxed);
    long long hysteresis = (long long)debounceSamples.load(std::memory_order_relaxed);
    float gravity = gravityAmount.load(std::memory_order_relaxed);

    float radiusFactor = std::min(1.0f, node.r / 25.0f);
    double jitter = (double)(dist(rng) * gravity * radiusFactor * 0.02f);
    double warpOffset = (double)momentaryWarpOffset.load(std::memory_order_relaxed);
    double nodePhaseOffset = (static_cast<double>(node.theta) / (2.0 * std::numbers::pi)) + jitter + warpOffset;
    
    double startRel = (startPhase + nodePhaseOffset) * (double)sides;
    double endRel   = (startPhase + (phaseIncrement * (double)numSamples) + nodePhaseOffset) * (double)sides;
    
    double nextInt = std::ceil(startRel);
    if (nextInt < endRel) {
        double d = nextInt - startRel;
        double rate = phaseIncrement * (double)sides;
        if (rate > 0.0) {
            int sampleOffset = static_cast<int>(d / rate);
            if (sampleOffset >= 0 && sampleOffset < numSamples) {
                long long globalTime = currentSampleTime + (long long)sampleOffset;
                if ((globalTime - node.lastTriggerTime) > hysteresis) {
                    TriggerEvent evt;
                    evt.sampleOffset = sampleOffset;
                    evt.noteNumber = 36 + (node.index % 60);
                    evt.velocity = std::fmin(1.0f, std::fmax(0.1f, node.r / 25.0f)); 
                    events.push_back(evt);
                    node.lastTriggerTime = globalTime;
                }
            }
        }
    }
    return events;
}

void GeometricQuantizer::snapNodePosition(VogelNode& node) { (void)node; }

void GeometricQuantizer::setMorphOffset(float o) { momentaryMorphOffset.store(o); }
void GeometricQuantizer::setSpeedOffset(float o) { momentarySpeedOffset.store(o); }
void GeometricQuantizer::setGravityOffset(float o) { momentaryGravityOffset.store(o); }
void GeometricQuantizer::setNoteOffset(float o) { momentaryNoteOffset.store(o); }

bool GeometricQuantizer::checkIntersection(VogelNode& node, float currentPhase) {
    float sides = currentSidesVisible.load() + momentarySidesOffset.load();
    float angle = std::atan2(node.y, node.x);
    float interval = 2.0f * (float)std::numbers::pi / sides;
    float localAngle = std::fmod(angle + (float)std::numbers::pi * 2.0f, interval) - (interval / 2.0f);
    float polyR = std::cos((float)std::numbers::pi / sides) / std::cos(localAngle);
    
    float nodeR = std::sqrt(node.x * node.x + node.y * node.y);
    float targetR = polyR * 35.0f * currentPhase; // Approximate Mothership scale

    if (std::abs(nodeR - targetR) < 0.5f) {
        if (node.lastTriggerTime == 0) return true;
    }
    return false;
}
