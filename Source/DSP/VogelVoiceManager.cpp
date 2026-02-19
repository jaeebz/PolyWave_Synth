/*
  ==============================================================================
    PolyPulse Project
    File: VogelVoiceManager.cpp
    Tag: #CORE
  ==============================================================================
*/

#include "VogelVoiceManager.h"
#include <random>

VogelVoiceManager::VogelVoiceManager() {
    for (int i = 0; i < 64; ++i) {
        partialsK[i].active = false; partialsS[i].active = false; partialsP[i].active = false; partialsF[i].active = false;
    }
}

void VogelVoiceManager::prepare(double sampleRate) {
    currentSampleRate = sampleRate; juce::dsp::ProcessSpec spec; spec.sampleRate = sampleRate; spec.maximumBlockSize = 1024; spec.numChannels = 2;
    for (int i = 0; i < 4; ++i) { 
        layerFilters[i].prepare(spec); 
        smoothedWarps[i].reset(sampleRate, 0.1); 
        smoothedFilterVals[i].reset(sampleRate, 0.1); 
    }
    for (int i = 0; i < 64; ++i) {
        int maxDelay = static_cast<int>(sampleRate * 2.0); partialsP[i].delayBuffer.assign(maxDelay, 0.0f); partialsP[i].delayPos = 0;
        partialsF[i].filter.prepare(spec); partialsF[i].tiltFilter.prepare(spec); partialsK[i].jitterOffset = noiseGen.nextFloat() * 2.0f - 1.0f;
    }
}

void VogelVoiceManager::noteOn(int midiNoteNumber, float decayTime, float velocity) {
    isNoteActive = true; currentBaseFrequency = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber); 
    decayRate = std::pow(0.001f, 1.0f / (decayTime * (float)currentSampleRate)); radialVelocity = 15.0f * velocity; if (isGongMode) envelope = velocity;
    for (int i = 0; i < 64; ++i) {
        auto& p = partialsP[i]; p.delayPos = 0; 
        if (i < (int)(layerDensities[2] * 64.0f)) { for (float& sample : p.delayBuffer) sample = noiseGen.nextFloat() * 2.0f - 1.0f; p.currentAmplitude = velocity; }
        else { p.currentAmplitude = 0.0f; }
    }
}

void VogelVoiceManager::noteOff() { isNoteActive = false; }
void VogelVoiceManager::setDroneMode(bool shouldDrone) { isDroneMode = shouldDrone; }
void VogelVoiceManager::setGongMode(bool shouldGong) { isGongMode = shouldGong; }
void VogelVoiceManager::bow(float velocity) { bowLevel = velocity; }

static int fibonacci(int n) {
    if (n <= 0) return 0; if (n == 1) return 1; int a = 0, b = 1; for (int i = 2; i <= n; ++i) { int temp = a + b; a = b; b = temp; } return b;
}

void VogelVoiceManager::updateSpiral(const std::array<LayerParams, 4>& layers) {
    grainExtension = 0.1f + (layers[2].special * 49.9f); // 0.1x to 50x range
    pluckPitchEnv = layers[2].pulseWarp; darkMatter = layers[1].special; turbulence = layers[3].special;
    for (int i = 0; i < 4; ++i) { 
        layerDensities[i] = layers[i].density; 
        perLayerWarp[i] = layers[i].pulseWarp; 
        smoothedWarps[i].setTargetValue(layers[i].pulseWarp);
        smoothedFilterVals[i].setTargetValue(layers[i].filterVal);
    } 
    masterSpeed = layers[0].speed; masterDecay = layers[2].decay; 
    updateLayer(partialsK, layers[0], 0); updateLayer(partialsS, layers[1], 1); updateLayer(partialsP, layers[2], 2); updateLayer(partialsF, layers[3], 3);
    burstOffset += radialVelocity; radialVelocity *= 0.92f; burstOffset *= 0.95f;
}

void VogelVoiceManager::updateLayer(std::array<Partial, 64>& layer, const LayerParams& params, int layerIdx) {
    float gainScale = (layerIdx == 1) ? 0.7f : 1.0f; if (layerIdx == 2) gainScale *= 4.0f; 
    float divergence = params.divergence; if (layerIdx == 1) divergence *= -1.0f;
    for (int n = 0; n < 64; ++n) {
        float n_flt = static_cast<float>(n); float r = currentBaseFrequency * std::pow(n_flt + 1.0f, 0.5f * params.gravity); if (layerIdx == 2) r += burstOffset;
        float freq = 0.0f; float pitchEnv = 1.0f + (params.gravity - 0.5f) * envelope * 2.0f; 
        if (layerIdx == 0) {
            float detune = (float)(n % 2 == 0 ? 1 : -1) * (params.divergence * 0.5f * (float)n); 
            freq = std::clamp(r * pitchEnv, 20.0f, 20000.0f); freq *= std::pow(2.0f, detune / 1200.0f); freq *= std::pow(2.0f, (layer[n].jitterOffset * params.special * 200.0f) / 1200.0f);
        } else if (layerIdx == 3) {
            float formantMod = 1.0f + params.pulseWarp * 0.5f * std::sin((float)n * 0.5f); freq = std::clamp(currentBaseFrequency * (float)fibonacci((n % 12) + 1) * formantMod * pitchEnv, 20.0f, 20000.0f);
        } else { freq = std::clamp(r * pitchEnv, 20.0f, 20000.0f); }
        layer[n].phaseIncrement = (freq * juce::MathConstants<float>::twoPi) / static_cast<float>(currentSampleRate); layer[n].initialFrequency = freq;
        float maxR = currentBaseFrequency * std::pow(64.0f, 0.5f * params.gravity); layer[n].gain = (maxR > 0.01f ? (r / maxR) : 1.0f) * gainScale;
        float theta = n_flt * divergence; float normX = (maxR > 0.01f) ? std::clamp((r * cosf(theta)) / maxR, -1.0f, 1.0f) : 0.0f; layer[n].panLeft = 0.5f * (1.0f - normX); layer[n].panRight = 0.5f * (1.0f + normX);
        if (layerIdx == 3) {
            float q = 1.0f + params.density * 70.0f; auto coeffs = juce::dsp::IIR::Coefficients<float>::makeBandPass(currentSampleRate, std::clamp(freq * (1.0f + 0.2f * turbulence * sinf(turbulenceLFO * (float)(n+1) * 0.1f)), 20.0f, 20000.0f), q);
            *layer[n].filter.coefficients = *coeffs; float gainDb = (params.pulseWarp - 0.5f) * 24.0f; auto tiltCoeffs = juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate, 1000.0f, 0.707f, juce::Decibels::decibelsToGain(gainDb));
            *layer[n].tiltFilter.coefficients = *tiltCoeffs;
        }
    }
}

void VogelVoiceManager::process(juce::AudioBuffer<float>& buffer, const std::array<float, 4>& layerLevels) {
    auto* left = buffer.getWritePointer(0); auto* right = buffer.getWritePointer(1); int numSamples = buffer.getNumSamples(); float twoPi = juce::MathConstants<float>::twoPi;
    for (int s = 0; s < numSamples; ++s) {
        if (isDroneMode) envelope = 1.0f; else if (isGongMode) { envelope *= decayRate; envelope = std::max(envelope, bowLevel); } else { if (isNoteActive) { envelope += 0.01f; if (envelope > 1.0f) envelope = 1.0f; } else envelope *= decayRate; }
        turbulenceLFO += 0.0001f * (1.0f + turbulence * 5.0f) * std::abs(masterSpeed); if (turbulenceLFO > twoPi) turbulenceLFO -= twoPi;
        
        float finalL = 0.0f, finalR = 0.0f;
        if (envelope < 0.0001f) continue;

        auto processLayer = [&](std::array<Partial, 64>& layer, float phaseOff, bool isS, int idx) {
            float sL = 0.0f, sR = 0.0f;
            float density = layerDensities[idx]; float activePartials = density * 64.0f; float warp = smoothedWarps[idx].getNextValue();
            for (int i = 0; i < 64; ++i) {
                float partialFade = std::clamp(activePartials - (float)i, 0.0f, 1.0f); if (partialFade <= 0.0f) continue; auto& p = layer[i];
                float phase = p.currentPhase + phaseOff; float val = sinf(phase + warp * sinf(phase));
                if (isS) { float foldAmt = 1.0f + warp * 8.0f; val = std::sin(val * foldAmt); if (darkMatter > 0.01f) val = std::tanh(val * (1.0f + darkMatter * 4.0f)); }
                float amp = p.gain * envelope * partialFade * layerLevels[idx] * 0.15f; sL += val * amp * p.panLeft; sR += val * amp * p.panRight; p.currentPhase += p.phaseIncrement; if (p.currentPhase >= twoPi) p.currentPhase -= twoPi;
            }
            
            float fv = smoothedFilterVals[idx].getNextValue();
            if (fv >= 0.0f) { layerFilters[idx].setType(juce::dsp::StateVariableTPTFilterType::lowpass); layerFilters[idx].setCutoffFrequency(juce::jmap(std::pow(fv, 0.3f), 0.0f, 1.0f, 20000.0f, 200.0f)); }
            else { layerFilters[idx].setType(juce::dsp::StateVariableTPTFilterType::highpass); layerFilters[idx].setCutoffFrequency(juce::jmap(1.0f - std::pow(std::abs(fv), 0.3f), 0.0f, 1.0f, 20.0f, 2000.0f)); }
            
            juce::AudioBuffer<float> temp(2, 1); temp.setSample(0, 0, sL); temp.setSample(1, 0, sR);
            juce::dsp::AudioBlock<float> block(temp); juce::dsp::ProcessContextReplacing<float> context(block); layerFilters[idx].process(context);
            finalL += temp.getSample(0, 0); finalR += temp.getSample(1, 0);
        };

        processLayer(partialsK, 0.0f, false, 0); processLayer(partialsS, 0.25f, true, 1);

        // Pericarp
        {
            float sL = 0.0f, sR = 0.0f;
            float pDensity = layerDensities[2] * 64.0f;
            for (int i = 0; i < 64; ++i) {
                auto& p = partialsP[i]; float partialFade = std::clamp(pDensity - (float)i, 0.0f, 1.0f); if (partialFade <= 0.001f && p.currentAmplitude < 0.001f) continue;
                float pitchMod = 1.0f + pluckPitchEnv * p.currentAmplitude; float effFreq = std::clamp(p.initialFrequency * pitchMod / std::max(0.001f, grainExtension), 0.5f, 20000.0f);
                int delayTicks = std::clamp(static_cast<int>(currentSampleRate / effFreq), 2, (int)p.delayBuffer.size() - 1); int readPos = p.delayPos - delayTicks; if (readPos < 0) readPos += p.delayBuffer.size();
                float delayedSample = p.delayBuffer[readPos]; float damping = std::clamp(0.9f + (masterDecay * 0.09f), 0.9f, 0.999f); p.delayBuffer[p.delayPos] = delayedSample * damping;
                if (++p.delayPos >= p.delayBuffer.size()) p.delayPos = 0; float amp = p.gain * envelope * partialFade * layerLevels[2] * 0.3f; sL += delayedSample * amp * p.panLeft; sR += delayedSample * amp * p.panRight; p.currentAmplitude *= (0.99f + 0.0099f * std::clamp(decayRate, 0.0f, 1.0f));
            }
            float fv = smoothedFilterVals[2].getNextValue();
            if (fv >= 0.0f) { layerFilters[2].setType(juce::dsp::StateVariableTPTFilterType::lowpass); layerFilters[2].setCutoffFrequency(juce::jmap(std::pow(fv, 0.3f), 0.0f, 1.0f, 20000.0f, 200.0f)); }
            else { layerFilters[2].setType(juce::dsp::StateVariableTPTFilterType::highpass); layerFilters[2].setCutoffFrequency(juce::jmap(1.0f - std::pow(std::abs(fv), 0.3f), 0.0f, 1.0f, 20.0f, 2000.0f)); }
            juce::AudioBuffer<float> temp(2, 1); temp.setSample(0, 0, sL); temp.setSample(1, 0, sR);
            juce::dsp::AudioBlock<float> block(temp); juce::dsp::ProcessContextReplacing<float> context(block); layerFilters[2].process(context);
            finalL += temp.getSample(0, 0); finalR += temp.getSample(1, 0);
        }

        // Friction
        {
            float sL = 0.0f, sR = 0.0f;
            float noise = noiseGen.nextFloat() * 2.0f - 1.0f; float fDensity = layerDensities[3] * 64.0f;
            for (int i = 0; i < 64; ++i) {
                float fade = std::clamp(fDensity - (float)i, 0.0f, 1.0f); if (fade <= 0.0f) continue; float filtered = partialsF[i].filter.processSample(noise); filtered = partialsF[i].tiltFilter.processSample(filtered);
                float amp = partialsF[i].gain * envelope * 2.0f * fade * layerLevels[3] * 0.15f; sL += filtered * amp * partialsF[i].panLeft; sR += filtered * amp * partialsF[i].panRight;
            }
            float fv = smoothedFilterVals[3].getNextValue();
            if (fv >= 0.0f) { layerFilters[3].setType(juce::dsp::StateVariableTPTFilterType::lowpass); layerFilters[3].setCutoffFrequency(juce::jmap(std::pow(fv, 0.3f), 0.0f, 1.0f, 20000.0f, 200.0f)); }
            else { layerFilters[3].setType(juce::dsp::StateVariableTPTFilterType::highpass); layerFilters[3].setCutoffFrequency(juce::jmap(1.0f - std::pow(std::abs(fv), 0.3f), 0.0f, 1.0f, 20.0f, 2000.0f)); }
            juce::AudioBuffer<float> temp(2, 1); temp.setSample(0, 0, sL); temp.setSample(1, 0, sR);
            juce::dsp::AudioBlock<float> block(temp); juce::dsp::ProcessContextReplacing<float> context(block); layerFilters[3].process(context);
            finalL += temp.getSample(0, 0); finalR += temp.getSample(1, 0);
        }

        left[s] += finalL; right[s] += finalR;
    }
    bowLevel *= 0.999f;
}
