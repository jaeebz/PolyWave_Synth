#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

/**
 * @brief Oscillator implementation using Vogel's Phyllotaxis model with curvature warp
 * 
 * Implements the curvature warp formula: r = n^(0.5 * warp)
 * where n is the node index and warp controls the spiral curvature
 */
class VogelOscillator
{
public:
    VogelOscillator()
    {
        // Initialize the smoothed warp value
        warpSmoothed.reset(1.0f); // Default smoothing time of 1 second
    }

    ~VogelOscillator() = default;

    /**
     * @brief Prepare the oscillator for processing
     * @param sampleRate The audio sample rate
     */
    void prepare(double sampleRate)
    {
        this->sampleRate = sampleRate;
        warpSmoothed.reset(sampleRate, 0.05); // 50ms smoothing time
    }

    /**
     * @brief Set the warp factor for the Vogel spiral
     * @param newWarp The warp factor (controls curvature of the spiral)
     */
    void setWarp(float newWarp)
    {
        warpSmoothed.setTargetValue(newWarp);
    }

    /**
     * @brief Calculate the radius for a given node index using the curvature warp formula
     * Formula: r = n^(0.5 * warp)
     * @param nodeIndex The index of the node in the Vogel spiral
     * @return The calculated radius
     */
    float calculateRadius(int nodeIndex) const
    {
        float currentWarp = warpSmoothed.getCurrentValue();
        float exponent = 0.5f * currentWarp;
        
        // Using the curvature warp formula: r = n^(0.5 * warp)
        if (nodeIndex <= 0)
            return 0.0f;
            
        return std::pow(static_cast<float>(nodeIndex), exponent);
    }

    /**
     * @brief Process a single sample with the current warp value
     * @param nodeIndex The index of the node to process
     * @return The processed sample value
     */
    float processSample(int nodeIndex)
    {
        // Update the smoothed value
        float currentWarp = warpSmoothed.getNextValue();
        
        // Calculate the radius using the curvature warp formula
        float radius = calculateRadius(nodeIndex);
        
        // Generate a periodic signal based on the radius
        // This could be adapted based on specific oscillator needs
        float phase = radius * juce::MathConstants<float>::twoPi;
        return std::sin(phase);
    }

    /**
     * @brief Reset the internal state of the oscillator
     */
    void reset()
    {
        warpSmoothed.setCurrentAndTargetValue(warpSmoothed.getTargetValue());
    }

private:
    double sampleRate = 44100.0;
    
    // Use LinearSmoothedValue for smooth transitions of the warp factor
    juce::LinearSmoothedValue<float> warpSmoothed;
};