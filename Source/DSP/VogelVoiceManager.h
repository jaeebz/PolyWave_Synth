#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <vector>
#include <cmath>
#include <atomic>

class VogelVoiceManager {
public:
    VogelVoiceManager();
    ~VogelVoiceManager() = default;

    void prepare(double sampleRate, int samplesPerBlock);
    
    struct LayerParams {
        float divergence;
        float scaling;
        float density;
        float gravity;
        float pulseWarp;
        float decay;
        bool active;
        float special;
        float speed;
        float filterVal;
    };

    void updateSpiral(const std::array<LayerParams, 4>& layers);
    void process(juce::AudioBuffer<float>& buffer, const std::array<float, 4>& layerLevels);
    
    void noteOn(int midiNoteNumber, float decayTime, float velocity = 1.0f);
    void noteOff();
    void setDroneMode(bool shouldDrone);
    void setGongMode(bool shouldGong);
    void bow(float velocity);
    
    float getBurstOffset() const { return burstOffset.load(); }
    float getLayerPAmplitude(int index) const { return (index >= 0 && index < 64) ? partialsP[index].currentAmplitude.load() : 0.0f; }
    float getEnvelope() const { return envelope.load(); }

private:
    struct Partial {
        float currentPhase = 0.0f;
        float phaseIncrement = 0.0f;
        float gain = 0.0f;
        float panLeft = 0.5f;
        float panRight = 0.5f;
        bool active = false;
        
        std::vector<float> delayBuffer;
        int delayPos = 0;
        std::atomic<float> currentAmplitude { 0.0f };
        float initialFrequency = 0.0f;
        
        juce::dsp::IIR::Filter<float> filter;
        juce::dsp::IIR::Filter<float> tiltFilter;
        float jitterOffset = 0.0f;
    };

    std::array<Partial, 64> partialsK;
    std::array<Partial, 64> partialsS;
    std::array<Partial, 64> partialsP;
    std::array<Partial, 64> partialsF;
    double currentSampleRate = 44100.0;
    float currentBaseFrequency = 440.0f;
    
    std::atomic<float> envelope { 0.0f };
    float decayRate = 0.0f;
    bool isNoteActive = false;
    bool isDroneMode = false;
    bool isGongMode = false;
    float bowLevel = 0.0f;
    float masterSpeed = 1.0f;
    float masterDecay = 0.5f;
    std::array<float, 4> layerDensities;
    
    std::atomic<float> burstOffset { 0.0f };
    float radialVelocity = 0.0f;
    float pluckPitchEnv = 0.0f; 
    float grainExtension = 1.0f;
    float darkMatter = 0.0f;
    float turbulence = 0.0f;
    float turbulenceLFO = 0.0f;

    juce::Random noiseGen;

    std::array<juce::dsp::StateVariableTPTFilter<float>, 4> layerFilters;
    std::array<juce::AudioBuffer<float>, 4> layerBuffers;
    std::array<juce::LinearSmoothedValue<float>, 4> smoothedWarps;
    std::array<juce::LinearSmoothedValue<float>, 4> smoothedFilterVals;

    void updateLayer(std::array<Partial, 64>& layer, const LayerParams& params, int layerIdx);
};
