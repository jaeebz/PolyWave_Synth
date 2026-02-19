/*
  ==============================================================================
    PolyPulse Project
    File: ModSourcePuck.h
    Tag: #UI
  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <functional>

class ModSourcePuck : public juce::Component {
public:
    ModSourcePuck(const juce::String& sourceID, juce::Colour color);
    ~ModSourcePuck() override;

    void paint(juce::Graphics&) override;
    void mouseDown(const juce::MouseEvent&) override;
    void setActive(bool shouldBeActive) { isActive = shouldBeActive; repaint(); }

    std::function<void()> onClick;

private:
    juce::String sourceID;
    juce::Colour color;
    bool isActive = false;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ModSourcePuck)
};
