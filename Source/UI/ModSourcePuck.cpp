/*
  ==============================================================================
    PolyPulse Project
    File: ModSourcePuck.cpp
    Tag: #UI
  ==============================================================================
*/

#include "ModSourcePuck.h"

ModSourcePuck::ModSourcePuck(const juce::String& id, juce::Colour c) : sourceID(id), color(c) {}
ModSourcePuck::~ModSourcePuck() {}


void ModSourcePuck::paint(juce::Graphics& g) {
    auto b = getLocalBounds().toFloat().reduced(2);
    
    if (isActive) {
        g.setColour(color.withAlpha(0.4f));
        g.fillRoundedRectangle(b, 4.0f);
        g.setColour(juce::Colours::white);
        g.drawRoundedRectangle(b, 4.0f, 2.5f);
    } else {
        g.setColour(color.withAlpha(0.2f));
        g.fillRoundedRectangle(b, 4.0f);
        g.setColour(color);
        g.drawRoundedRectangle(b, 4.0f, 1.0f);
    }
    
    g.setFont(juce::FontOptions("Courier New", 12.0f, juce::Font::bold));
    g.drawText(sourceID, b, juce::Justification::centred);
}


void ModSourcePuck::mouseDown(const juce::MouseEvent& e) {
    if (onClick) onClick();
    (void)e;
    if (auto* container = juce::DragAndDropContainer::findParentDragContainerFor(this)) {
        container->startDragging("MOD_SOURCE_" + sourceID, this);
    }
}
