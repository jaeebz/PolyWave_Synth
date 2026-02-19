/*
  ==============================================================================
    PolyPulse Project
    File: ModDepthDial.h
    Tag: #UI
  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class ModDepthDial : public juce::Slider {
public:
    ModDepthDial() {
        setSliderStyle(juce::Slider::RotaryVerticalDrag);
        setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    }
    ~ModDepthDial() override {}

    void paint(juce::Graphics& g) override {
        auto bounds = getLocalBounds().toFloat();
        auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f - 2.0f;
        auto centre = bounds.getCentre();

        g.setColour(juce::Colours::black.withAlpha(0.3f));
        g.fillEllipse(centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

        juce::Colour c = findColour(juce::Slider::rotarySliderFillColourId);
        g.setColour(c.withAlpha(0.2f));
        g.drawEllipse(centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f, 1.0f);

        float val = (float)getValue();
        float angle = juce::jmap(val, (float)getMinimum(), (float)getMaximum(), 
                                 juce::MathConstants<float>::pi * 1.2f, juce::MathConstants<float>::pi * 2.8f);

        juce::Path p;
        p.addCentredArc(centre.x, centre.y, radius, radius, 0.0f, juce::MathConstants<float>::pi * 1.2f, angle, true);
        g.setColour(c);
        g.strokePath(p, juce::PathStrokeType(2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }
};
