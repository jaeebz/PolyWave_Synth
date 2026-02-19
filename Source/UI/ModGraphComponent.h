/*
  ==============================================================================
    PolyPulse Project
    File: ModGraphComponent.h
    Tag: #UI
  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../Core/LFO.h"

class ModGraphComponent : public juce::Component {
public:
    enum class Type { Envelope, LFO, Random };

    ModGraphComponent(Type type);
    ~ModGraphComponent() override;

    void paint(juce::Graphics&) override;
    void resized() override;

    void setPhase(float newPhase);
    void setType(Type newType) { type = newType; repaint(); }
    Type getType() const { return type; }
    void setLFOType(LFO::Waveform newWave) { lfoWave = newWave; repaint(); }
    void setADSR(float a, float d, float s, float r) { attack = a; decay = d; sustain = s; release = r; repaint(); }
    void setDestinationName(const juce::String& name) { destName = name; repaint(); }
    void setLabel(const juce::String& l) { label = l; repaint(); }

    // Interaction
    void mouseDown(const juce::MouseEvent&) override;
    void mouseDrag(const juce::MouseEvent&) override;

    void setupAttachments(juce::AudioProcessorValueTreeState& apvts, const juce::String& prefix);

private:
    juce::Slider rateSlider, phaseSlider;

    juce::Slider attackSlider, decaySlider, sustainSlider, releaseSlider;
    juce::Slider smoothSlider; // rateSlider is already there
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attackAttach, decayAttach, sustainAttach, releaseAttach, smoothAttach;

    juce::ComboBox shapeBox;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> rateAttach, phaseAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> shapeAttach;

    Type type;
    float phase = 0.0f;
    LFO::Waveform lfoWave = LFO::Waveform::Sine;
    juce::String destName = "";
    juce::String label = "";

    // Envelope points (normalized 0-1)
    float attack = 0.1f, decay = 0.2f, sustain = 0.5f, release = 0.3f;
    int selectedPoint = -1;

    void drawEnvelope(juce::Graphics& g);
    void drawLFO(juce::Graphics& g);
    void drawRandom(juce::Graphics& g);
    void drawPlayhead(juce::Graphics& g);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ModGraphComponent)
};
