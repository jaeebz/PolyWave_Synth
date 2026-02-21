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

void VogelVoiceManager::prepare(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate; 
    juce::dsp::ProcessSpec spec; 
    spec.sampleRate = sampleRate; 
    spec.maximumBlockSize = 4096; 
    spec.numChannels = 2;
    for (int i = 0; i < 4; ++i) { 
        layerFilters[i].prepare(spec); 
        layerBuffers[i].setSize(2, 4096);
        smoothedWarps[i].reset(sampleRate, 0.1); 
        smoothedFilterVals[i].reset(sampleRate, 0.1); 
    }
    for (int i = 0; i < 64; ++i) {
        int maxDelay = static_cast<int>(sampleRate * 2.0); 
        partialsP[i].delayBuffer.assign(maxDelay, 0.0f); 
        partialsP[i].delayPos = 0;
        partialsF[i].filter.prepare(spec); 
        partialsF[i].tiltFilter.prepare(spec); 
        partialsK[i].jitterOffset = noiseGen.nextFloat() * 2.0f - 1.0f;
    }
}
void VogelVoiceManager::noteOn(int midiNoteNumber, float decayTime, float velocity) {
    isNoteActive = true; 
    currentBaseFrequency = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber); 
    decayRate = std::pow(0.001f, 1.0f / (decayTime * (float)currentSampleRate)); 
    radialVelocity = 15.0f * velocity; 
    if (isGongMode) envelope.store(velocity);
    for (int i = 0; i < 64; ++i) {
        auto& p = partialsP[i]; 
        p.delayPos = 0; 
        std::fill(p.delayBuffer.begin(), p.delayBuffer.end(), 0.0f);
        if (i < (int)(layerDensities[2] * 64.0f)) {
            float freq = p.initialFrequency > 20.0f ? p.initialFrequency : currentBaseFrequency;
            int delayTicks = std::clamp(static_cast<int>(currentSampleRate / freq), 2, (int)p.delayBuffer.size() - 1);
            for (int s = 0; s < delayTicks; ++s) 
                p.delayBuffer[s] = (noiseGen.nextFloat() * 2.0f - 1.0f) * velocity;
            p.currentAmplitude.store(velocity); 
        } else { 
            p.currentAmplitude.store(0.0f); 
        }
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
    grainExtension = 0.1f + (layers[2].special * 49.9f); 
    pluckPitchEnv = layers[2].pulseWarp; 
    darkMatter = layers[1].special; 
    turbulence = layers[3].special;
    for (int i = 0; i < 4; ++i) { 
        layerDensities[i] = layers[i].density; 
        smoothedWarps[i].setTargetValue(layers[i].pulseWarp);
        smoothedFilterVals[i].setTargetValue(layers[i].filterVal);
    } 
    masterSpeed = layers[0].speed; 
    masterDecay = layers[2].decay; 
    updateLayer(partialsK, layers[0], 0); 
    updateLayer(partialsS, layers[1], 1); 
    updateLayer(partialsP, layers[2], 2); 
    updateLayer(partialsF, layers[3], 3);
    burstOffset.store(burstOffset.load() + radialVelocity); 
    radialVelocity *= 0.92f; 
    burstOffset.store(burstOffset.load() * 0.95f);
}
void VogelVoiceManager::updateLayer(std::array<Partial, 64>& layer, const LayerParams& params, int layerIdx) {
    float gainScale = (layerIdx == 1) ? 0.7f : 1.0f; 
    if (layerIdx == 2) gainScale *= 4.0f; 
    float divergence = params.divergence; 
    if (layerIdx == 1) divergence *= -1.0f;
    float env_cached = envelope.load();
    for (int n = 0; n < 64; ++n) {
        float n_flt = static_cast<float>(n); 
        float r = currentBaseFrequency * std::pow(n_flt + 1.0f, 0.5f * params.gravity); 
        if (layerIdx == 2) r += burstOffset.load();
        float freq = 0.0f; 
        float pitchEnv = 1.0f + (params.gravity - 0.5f) * env_cached * 2.0f; 
        if (layerIdx == 0) {
            float detune = (float)(n % 2 == 0 ? 1 : -1) * (params.divergence * 0.5f * (float)n); 
            freq = std::clamp(r * pitchEnv, 20.0f, 20000.0f); 
            freq *= std::pow(2.0f, detune / 1200.0f); 
            freq *= std::pow(2.0f, (layer[n].jitterOffset * params.special * 200.0f) / 1200.0f);
        } else if (layerIdx == 3) {
            float formantMod = 1.0f + params.pulseWarp * 0.5f * std::sin((float)n * 0.5f); 
            freq = std::clamp(currentBaseFrequency * (float)fibonacci((n % 12) + 1) * formantMod * pitchEnv, 20.0f, 20000.0f);
        } else { 
            freq = std::clamp(r * pitchEnv, 20.0f, 20000.0f); 
        }
        layer[n].phaseIncrement = (freq * juce::MathConstants<float>::twoPi) / static_cast<float>(currentSampleRate); 
        layer[n].initialFrequency = freq;
        float maxR = currentBaseFrequency * std::pow(64.0f, 0.5f * params.gravity); 
        layer[n].gain = (maxR > 0.01f ? (r / maxR) : 1.0f) * gainScale;
        float theta = n_flt * divergence; 
        float normX = (maxR > 0.01f) ? std::clamp((r * std::cos(theta)) / maxR, -1.0f, 1.0f) : 0.0f; 
        layer[n].panLeft = 0.5f * (1.0f - normX); 
        layer[n].panRight = 0.5f * (1.0f + normX);
        if (layerIdx == 3) {
            float q = 1.0f + params.density * 70.0f; 
            auto coeffs = juce::dsp::IIR::Coefficients<float>::makeBandPass(currentSampleRate, std::clamp(freq, 20.0f, 20000.0f), q);
            *layer[n].filter.coefficients = *coeffs; 
            float gainDb = (params.pulseWarp - 0.5f) * 24.0f; 
            auto tiltCoeffs = juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate, 1000.0f, 0.707f, juce::Decibels::decibelsToGain(gainDb));
            *layer[n].tiltFilter.coefficients = *tiltCoeffs;
        }
    }
}
void VogelVoiceManager::process(juce::AudioBuffer<float>& buffer, const std::array<float, 4>& layerLevels) {
    auto numSamples = buffer.getNumSamples();
    if (numSamples > 4096) return;
    float twoPi = juce::MathConstants<float>::twoPi;
    float env_cached = envelope.load();
    for (int s = 0; s < numSamples; ++s) {
        if (isDroneMode) env_cached = 1.0f;
        else if (isGongMode) { env_cached *= decayRate; env_cached = std::max(env_cached, bowLevel); }
        else { if (isNoteActive) { env_cached += 0.01f; if (env_cached > 1.0f) env_cached = 1.0f; } else env_cached *= decayRate; }
        turbulenceLFO += 0.0001f * (1.0f + turbulence * 5.0f) * std::abs(masterSpeed);
        if (turbulenceLFO > twoPi) turbulenceLFO -= twoPi;
    }
    envelope.store(env_cached);
    if (env_cached < 0.0001f) return;
    for (int idx = 0; idx < 4; ++idx) {
        auto& layerBuffer = layerBuffers[idx];
        layerBuffer.setSize(2, (int)numSamples, false, false, false);
        layerBuffer.clear();
        auto* lOut = layerBuffer.getWritePointer(0);
        auto* rOut = layerBuffer.getWritePointer(1);
        float density = layerDensities[idx];
        float activePartialsCount = density * 64.0f;
        float level = layerLevels[idx];
        if (idx == 0 || idx == 1) {
            auto& partials = (idx == 0) ? partialsK : partialsS;
            float phaseOff = (idx == 1) ? 0.25f : 0.0f;
            bool isS = (idx == 1);
            for (int i = 0; i < 64; ++i) {
                float partialFade = std::clamp(activePartialsCount - (float)i, 0.0f, 1.0f);
                if (partialFade <= 0.0f) continue;
                auto& p = partials[i];
                float ampBase = p.gain * env_cached * partialFade * level * 0.15f;
                auto warpSmoother = smoothedWarps[idx]; 
                for (int s = 0; s < numSamples; ++s) {
                    float warp = warpSmoother.getNextValue();
                    float phase = p.currentPhase + phaseOff;
                    float val = std::sin(phase + warp * std::sin(phase));
                    if (isS) {
                        float foldAmt = 1.0f + warp * 8.0f;
                        val = std::sin(val * foldAmt);
                        if (darkMatter > 0.01f) val = std::tanh(val * (1.0f + darkMatter * 4.0f));
                    }
                    lOut[s] += val * ampBase * p.panLeft;
                    rOut[s] += val * ampBase * p.panRight;
                    p.currentPhase += p.phaseIncrement;
                    if (p.currentPhase >= twoPi) p.currentPhase -= twoPi;
                }
            }
            smoothedWarps[idx].skip((int)numSamples); 
        } else if (idx == 2) {
            for (int i = 0; i < 64; ++i) {
                auto& p = partialsP[i];
                float partialFade = std::clamp(activePartialsCount - (float)i, 0.0f, 1.0f);
                float cur_amp = p.currentAmplitude.load();
                if (partialFade <= 0.001f && cur_amp < 0.001f) continue;
                float ampBase = p.gain * env_cached * partialFade * level * 0.3f;
                for (int s = 0; s < numSamples; ++s) {
                    float pitchMod = 1.0f + pluckPitchEnv * cur_amp;
                    float effFreq = std::clamp(p.initialFrequency * pitchMod / std::max(0.001f, grainExtension), 0.5f, 20000.0f);
                    int delayTicks = std::clamp(static_cast<int>(currentSampleRate / effFreq), 2, (int)p.delayBuffer.size() - 1);
                    int readPos = p.delayPos - delayTicks;
                    if (readPos < 0) readPos += (int)p.delayBuffer.size();
                    float delayedSample = p.delayBuffer[readPos];
                    float damping = std::clamp(0.9f + (masterDecay * 0.09f), 0.9f, 0.999f);
                    p.delayBuffer[p.delayPos] = delayedSample * damping;
                    if (++p.delayPos >= (int)p.delayBuffer.size()) p.delayPos = 0;
                    lOut[s] += delayedSample * ampBase * p.panLeft;
                    rOut[s] += delayedSample * ampBase * p.panRight;
                    cur_amp *= (0.99f + 0.0099f * std::clamp(decayRate, 0.0f, 1.0f));
                }
                p.currentAmplitude.store(cur_amp);
            }
        } else if (idx == 3) {
            for (int s = 0; s < numSamples; ++s) {
                float noise = (noiseGen.nextFloat() * 2.0f - 1.0f);
                for (int i = 0; i < 64; ++i) {
                    float fade = std::clamp(activePartialsCount - (float)i, 0.0f, 1.0f);
                    if (fade <= 0.0f) continue;
                    float filtered = partialsF[i].filter.processSample(noise);
                    filtered = partialsF[i].tiltFilter.processSample(filtered);
                    float amp = partialsF[i].gain * env_cached * 2.0f * fade * level * 0.15f;
                    lOut[s] += filtered * amp * partialsF[i].panLeft;
                    rOut[s] += filtered * amp * partialsF[i].panRight;
                }
            }
        }
        float fv = smoothedFilterVals[idx].getNextValue();
        smoothedFilterVals[idx].skip((int)numSamples - 1); 
        if (fv >= 0.0f) {
            layerFilters[idx].setType(juce::dsp::StateVariableTPTFilterType::lowpass);
            layerFilters[idx].setCutoffFrequency(juce::jmap(std::pow(std::abs(fv), 0.3f), 0.0f, 1.0f, 20000.0f, 200.0f));
        } else {
            layerFilters[idx].setType(juce::dsp::StateVariableTPTFilterType::highpass);
            layerFilters[idx].setCutoffFrequency(juce::jmap(1.0f - std::pow(std::abs(fv), 0.3f), 0.0f, 1.0f, 20.0f, 2000.0f));
        }
        juce::dsp::AudioBlock<float> block(layerBuffer, (size_t)numSamples);
        juce::dsp::ProcessContextReplacing<float> context(block);
        layerFilters[idx].process(context);
        for (int channel = 0; channel < 2; ++channel)
            buffer.addFrom(channel, 0, layerBuffer, channel, 0, (int)numSamples);
    }
    bowLevel *= 0.999f;
}
