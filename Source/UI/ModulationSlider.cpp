#include "ModulationSlider.h"
#include "../PluginProcessor.h"

ModulationSlider::ModulationSlider(PolyPulseAudioProcessor& p, const juce::String& pid)
    : processor(p), paramID(pid), slider()
{
    addAndMakeVisible(slider);
    addAndMakeVisible(nameLabel);
    addAndMakeVisible(valueDisplay);

    slider.setOpaque(false);
    nameLabel.setOpaque(false);
    valueDisplay.setOpaque(false);

    slider.setSliderStyle(juce::Slider::LinearHorizontal);
    slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);

    auto& apvts = processor.getAPVTS();
    auto paramRange = apvts.getParameterRange(paramID);
    slider.setRange(paramRange.start, paramRange.end, paramRange.interval);
    slider.setMouseDragSensitivity(500);
    slider.setInterceptsMouseClicks(true, true);
    slider.setPaintingIsUnclipped(true);

    auto* parameter = apvts.getParameter(paramID);
    juce::String displayName = parameter ? parameter->getName(128) : paramID;
    nameLabel.setText(displayName, juce::dontSendNotification);
    nameLabel.setFont(juce::FontOptions("Courier New", 11.0f, juce::Font::bold));
    nameLabel.setJustificationType(juce::Justification::left);
    nameLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);

    valueDisplay.setFont(juce::FontOptions("Courier New", 12.0f, juce::Font::plain));
    valueDisplay.setJustificationType(juce::Justification::right);
    valueDisplay.setColour(juce::Label::textColourId, juce::Colours::white);
    valueDisplay.setEditable(false);

    slider.onValueChange = [this]() {
        valueDisplay.setText(slider.getTextFromValue(slider.getValue()), juce::dontSendNotification);
    };

    valueDisplay.setText(slider.getTextFromValue(slider.getValue()), juce::dontSendNotification);
}

ModulationSlider::~ModulationSlider() {}

void ModulationSlider::resized()
{
    auto bounds = getLocalBounds();
    auto topRow = bounds.removeFromTop(15);
    
    nameLabel.setBounds(topRow.removeFromLeft(140));
    valueDisplay.setBounds(topRow);
    
    bounds.removeFromTop(3);
    slider.setBounds(bounds.removeFromTop(22));
}

void ModulationSlider::paint(juce::Graphics& g)
{
    (void)g;
}

void ModulationSlider::paintOverChildren(juce::Graphics& g)
{
    if (activeModSource.isNotEmpty() && std::abs(currentModDepth) > 0.001f)
    {
        // 1. Get the positions
        float thumbX = slider.getX() + slider.getPositionOfValue(slider.getValue());
        
        // Calculate the Total Range of the parameter
        float totalRange = (float)slider.getMaximum() - (float)slider.getMinimum();
        
        // Calculate the modulated value (Parameter Value + (Depth * Modulator_Value * Range))
        float modVal = (float)slider.getValue() + (currentModDepth * currentModVal * totalRange); 
        
        // Clamp it to the slider's range so it doesn't draw off-screen
        modVal = juce::jlimit((float)slider.getMinimum(), (float)slider.getMaximum(), modVal);
        float targetX = slider.getX() + slider.getPositionOfValue(modVal);
        
        // 2. Calculate the Rectangle (Handle Negative Widths)
        float rectX = std::min(thumbX, targetX);
        float rectW = std::abs(targetX - thumbX);
        
        // 3. Draw the Bipolar Bar
        if (rectW > 0.5f) 
        {
            g.setColour(juce::Colours::cyan.withAlpha(0.8f));
            // Draw centered vertically in the slider track area (8px thickness)
            g.fillRect(rectX, (float)slider.getY() + (slider.getHeight() * 0.5f) - 4.0f, rectW, 8.0f);
        }
        
        // Real-time dot
        g.setColour(juce::Colours::cyan);
        g.fillEllipse(targetX - 4.0f, (float)slider.getY() + (slider.getHeight() * 0.5f) - 4.0f, 8.0f, 8.0f);
    }
}

void ModulationSlider::setModulationValues(float val, float depth)
{
    if (currentModVal != val || currentModDepth != depth)
    {
        currentModVal = val;
        currentModDepth = depth;
        repaint();
    }
}

bool ModulationSlider::isInterestedInDragSource(const SourceDetails& dragSourceDetails)
{
    auto desc = dragSourceDetails.description.toString();
    return desc.contains("MOD_SOURCE");
}

void ModulationSlider::itemDropped(const SourceDetails& dragSourceDetails)
{
    auto sourceDesc = dragSourceDetails.description.toString();
    if (sourceDesc.isNotEmpty())
    {
        if (onModSourceDropped) onModSourceDropped(sourceDesc);
        setActiveModSource(sourceDesc);
        repaint();
    }
}

bool ModulationSlider::hitTest(int x, int y)
{
    return getLocalBounds().contains(x, y);
}
