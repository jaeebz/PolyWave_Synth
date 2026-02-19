#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <functional>

// Forward declaration of the processor to avoid circular includes
class PolyPulseAudioProcessor;

class ModulationSlider : public juce::Component, public juce::DragAndDropTarget
{
public:
    // This signature matches what PluginEditor.cpp is expecting
    ModulationSlider(PolyPulseAudioProcessor& p, const juce::String& pid);
    ~ModulationSlider() override;

    void paint(juce::Graphics& g) override;
    void paintOverChildren(juce::Graphics& g) override;
    void resized() override;

    void setModulationValues(float val, float depth);
    juce::String getActiveModSource() const { return activeModSource; }
    void setActiveModSource(const juce::String& source) { activeModSource = source; repaint(); }

    // Callback for when a mod source is dropped on this slider
    std::function<void(const juce::String&)> onModSourceDropped;

    // Fix Mod-Puck Drop Zone: Override hitTest for better drop zone detection
    bool hitTest(int x, int y) override;

    // Drag and drop methods for puck dropping
    bool isInterestedInDragSource(const SourceDetails& dragSourceDetails) override;
    void itemDropped(const SourceDetails& dragSourceDetails) override;

    // Accessor for the internal slider
    juce::Slider& getSlider() { return slider; }
    void setRange(double newMin, double newMax, double newInt) { slider.setRange(newMin, newMax, newInt); }

private:
    PolyPulseAudioProcessor& processor;
    juce::String paramID;

    // UI Components
    juce::Slider slider;
    juce::Label nameLabel;
    juce::Label valueDisplay;

    float currentModVal = 0.0f;
    float currentModDepth = 0.0f;
    juce::String activeModSource;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ModulationSlider)
};