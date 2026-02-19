/*
  ==============================================================================
    PolyPulse Project
    File: PluginEditor.h
    Tag: #CORE
  ==============================================================================
*/

#pragma once

#include "PluginProcessor.h"
#include "UI/VogelVisualizer.h"
#include "UI/ModulationSlider.h"
#include "UI/ModGraphComponent.h"
#include "UI/ModSourcePuck.h"
#include "UI/ModDepthDial.h"
#include <map>


class StackEditorSlot : public juce::Component {
public:
    StackEditorSlot() {}
    void addEditor(const juce::String& id, std::unique_ptr<juce::Component> editor) {
        auto* ptr = editor.get();
        editors[id] = std::move(editor);
        addAndMakeVisible(*ptr);
        ptr->setVisible(false);
        if (currentID.isEmpty()) showEditor(id);
    }
    void showEditor(const juce::String& id) {
        if (editors.count(id)) {
            for (auto& pair : editors) pair.second->setVisible(false);
            editors[id]->setVisible(true);
            currentID = id;
        }
    }
    void resized() override {
        for (auto& pair : editors) pair.second->setBounds(getLocalBounds());
    }

    void updatePhases(float time) {
        for (auto& pair : editors) {
            if (auto* g = dynamic_cast<ModGraphComponent*>(pair.second.get())) {
                if (g->getType() == ModGraphComponent::Type::Envelope) g->setPhase(std::fmod(time * 0.5f, 1.0f));
                else if (g->getType() == ModGraphComponent::Type::LFO) g->setPhase(std::fmod(time, 1.0f));
                else g->setPhase(std::fmod(time * 0.25f, 1.0f));
            }
        }
    }

private:
    std::map<juce::String, std::unique_ptr<juce::Component>> editors;
    juce::String currentID;
};

class PolyPulseAudioProcessorEditor : public juce::AudioProcessorEditor, 
                                      public juce::Button::Listener,
                                      public juce::ComboBox::Listener,
                                      public juce::Timer,
                                      public juce::DragAndDropContainer {
public:
    PolyPulseAudioProcessorEditor(PolyPulseAudioProcessor&);
    VogelVisualizer& getVisualizer() { return vogelVisualizer; }
    ~PolyPulseAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    void buttonClicked(juce::Button* button) override;
    void comboBoxChanged(juce::ComboBox* comboBoxThatHasChanged) override;
    void timerCallback() override;

    
    void updateLayerFocus();
    void updateDensitySliderRange();
    void refreshDialAttachment(ModulationSlider* slider);
    
    // LAYERED IDENTITY REGISTRY
    juce::String activeSources[4][9];
    int getCurrentActiveLayer() const { return currentActiveLayer; }


private:
    PolyPulseAudioProcessor& audioProcessor;
    VogelVisualizer vogelVisualizer;

    // Layer Focus Fix
    int currentActiveLayer = 0;

    // Top Bar
    juce::TextButton layerButtons[4];
    juce::Slider modeSlider;
    juce::Label modeLabel;
    juce::TextButton syncButton;
    juce::TextButton microButton;
    juce::TextButton geomButton, ghostGridButton;
    juce::TextButton classicButton;

    // Center Galaxy Parameters (Two Columns)
    juce::Label sidesLabel;
    ModulationSlider masterVolSlider, masterFilterSlider, levelSlider;
    ModulationSlider sidesSlider;
    juce::Label morphLabel;
    ModulationSlider morphSlider;
    juce::Label speedLabel;
    ModulationSlider speedSlider;
    juce::Label warpLabel;
    ModulationSlider warpSlider;
    juce::Label gravityLabel;
    ModulationSlider gravitySlider;
    juce::Label noteLabel;
    ModulationSlider noteSlider;
    juce::Label pitchLabel;
    ModulationSlider pitchSlider;
    juce::Label decayLabel;
    ModulationSlider decaySlider;
    juce::Label densityLabel;
    ModulationSlider densitySlider;
    ModDepthDial sidesDepth, morphDepth, speedDepth, warpDepth, gravityDepth, noteDepth, pitchDepth, decayDepth, densityDepth;
    juce::Slider modAmountSlider;

    // Mod Graphs (Vertical Stack)
    StackEditorSlot envSlot;
    StackEditorSlot lfoSlot;
    StackEditorSlot rndSlot;
    
    
    
    // Sidebar Pucks
    std::unique_ptr<ModSourcePuck> lfoPucks[4];
    std::unique_ptr<ModSourcePuck> envPucks[2]; // x2 per prompt
    std::unique_ptr<ModSourcePuck> randPucks[2]; // x2 per prompt

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> modeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> syncAttachment, microAttachment, geomAttachment, classicAttachment, ghostGridAttachment;
    
    // Dynamic Layer Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> 
        masterVolAttach, masterFilterAttach, levelAttach,
        sidesAttach, morphAttach, speedAttach, warpAttach, gravityAttach, 
        noteAttach, pitchAttach, decayAttach, densityAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sidesDepthAttach, morphDepthAttach, speedDepthAttach, warpDepthAttach, gravityDepthAttach, noteDepthAttach, pitchDepthAttach, decayDepthAttach, densityDepthAttach;

    void setupSlider(ModulationSlider& slider, const juce::String& label);
    void updateVisibility();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PolyPulseAudioProcessorEditor)
};
