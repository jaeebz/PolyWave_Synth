/*
  ==============================================================================
    PolyPulse Project
    File: ModGraphComponent.cpp
    Tag: #UI
  ==============================================================================
*/

#include "ModGraphComponent.h"
#include <cmath>

ModGraphComponent::ModGraphComponent(Type t) : type(t) {}
ModGraphComponent::~ModGraphComponent() {}

void ModGraphComponent::setPhase(float p) { phase = std::clamp(p, 0.0f, 1.0f); repaint(); }


void ModGraphComponent::paint(juce::Graphics& g) {
    auto b = getLocalBounds().toFloat();
    auto graphArea = b;
    auto controlsArea = graphArea.removeFromBottom(getHeight() * 0.25f);

    // Graph Background
    g.setColour(juce::Colours::black.withAlpha(0.5f));
    g.fillRoundedRectangle(graphArea, 4.0f);
    
    // Control Strip Background
    g.setColour(juce::Colours::black.withAlpha(0.8f));
    g.fillRoundedRectangle(controlsArea, 4.0f);

    g.setColour(juce::Colours::cyan.withAlpha(0.2f));
    g.drawRoundedRectangle(b, 4.0f, 1.0f);

    // Control Labels
    g.setColour(juce::Colours::white.withAlpha(0.6f));
    g.setFont(juce::FontOptions("Courier New", 12.0f, juce::Font::bold)); // +2pt from base (10->12)
    
    auto labelArea = controlsArea;
    if (type == Type::LFO) {
        int w = labelArea.getWidth() / 3;
        g.drawText("RATE", labelArea.removeFromLeft(w), juce::Justification::centredTop);
        g.drawText("PHASE", labelArea.removeFromLeft(w), juce::Justification::centredTop);
        g.drawText("SHAPE", labelArea, juce::Justification::centredTop);
    } else if (type == Type::Envelope) {
        int w = labelArea.getWidth() / 4;
        g.drawText("ATT", labelArea.removeFromLeft(w), juce::Justification::centredTop);
        g.drawText("DEC", labelArea.removeFromLeft(w), juce::Justification::centredTop);
        g.drawText("SUS", labelArea.removeFromLeft(w), juce::Justification::centredTop);
        g.drawText("REL", labelArea, juce::Justification::centredTop);
    } else if (type == Type::Random) {
        int w = labelArea.getWidth() / 2;
        g.drawText("RATE", labelArea.removeFromLeft(w), juce::Justification::centredTop);
        g.drawText("SMOOTH", labelArea, juce::Justification::centredTop);
    }

    // Strict clipping to Graph Area
    g.saveState();
    g.reduceClipRegion(graphArea.toNearestInt());


    if (type == Type::Envelope) drawEnvelope(g);
    else if (type == Type::LFO) {
        lfoWave = (LFO::Waveform)(shapeBox.getSelectedId() - 1);
        drawLFO(g);
    }
    else drawRandom(g);

    if (!destName.isEmpty()) {
        g.setFont(juce::FontOptions("Courier New", 12.0f, juce::Font::plain));
        g.setColour(juce::Colours::white.withAlpha(0.7f));
        g.drawText("-> " + destName.toUpperCase(), graphArea.reduced(5), juce::Justification::topRight);
    }

    if (label.isNotEmpty()) {
        g.setColour(juce::Colours::white.withAlpha(0.4f));
        g.setFont(juce::FontOptions("Courier New", 16.0f, juce::Font::bold));
        g.drawText(label, graphArea.reduced(5), juce::Justification::topLeft);
    }

    drawPlayhead(g);
    g.restoreState();
}

void ModGraphComponent::resized() {
    auto area = getLocalBounds();
    auto controlsArea = area.removeFromBottom(getHeight() * 0.25f);
    
    if (type == Type::LFO) {
        int w = controlsArea.getWidth() / 3;
        rateSlider.setBounds(controlsArea.removeFromLeft(w).reduced(5, 5));
        phaseSlider.setBounds(controlsArea.removeFromLeft(w).reduced(5, 5));
        shapeBox.setBounds(controlsArea.reduced(5, 10));
    } else if (type == Type::Envelope) {
        int w = controlsArea.getWidth() / 4;
        attackSlider.setBounds(controlsArea.removeFromLeft(w).reduced(2));
        decaySlider.setBounds(controlsArea.removeFromLeft(w).reduced(2));
        sustainSlider.setBounds(controlsArea.removeFromLeft(w).reduced(2));
        releaseSlider.setBounds(controlsArea.reduced(2));
    } else if (type == Type::Random) {
        int w = controlsArea.getWidth() / 2;
        rateSlider.setBounds(controlsArea.removeFromLeft(w).reduced(5, 5));
        smoothSlider.setBounds(controlsArea.reduced(5, 5));
    }
}

void ModGraphComponent::drawEnvelope(juce::Graphics& g) {
    auto b = getLocalBounds().toFloat().reduced(10, 15);
    auto graphArea = b;
    graphArea.removeFromBottom(getHeight() * 0.25f);
    auto drawB = graphArea;

    juce::Path p;
    p.startNewSubPath(drawB.getX(), drawB.getBottom());
    
    float totalTime = attack + decay + release; 
    float scaleX = drawB.getWidth() / std::max(1.0f, totalTime + 0.5f);

    p.lineTo(drawB.getX() + attack * scaleX, drawB.getY());
    p.lineTo(drawB.getX() + (attack + decay) * scaleX, drawB.getY() + (1.0f - sustain) * drawB.getHeight());
    p.lineTo(drawB.getX() + (attack + decay + 0.5f) * scaleX, drawB.getY() + (1.0f - sustain) * drawB.getHeight()); 
    p.lineTo(drawB.getX() + (attack + decay + 0.5f + release) * scaleX, drawB.getBottom());

    g.setColour(juce::Colours::cyan);
    g.strokePath(p, juce::PathStrokeType(2.0f));
}

void ModGraphComponent::drawLFO(juce::Graphics& g) {
    auto b = getLocalBounds().toFloat().reduced(10, 15);
    auto graphArea = b;
    graphArea.removeFromBottom(getHeight() * 0.25f);
    auto drawB = graphArea;

    juce::Path p;
    int steps = 100;
    for (int i = 0; i <= steps; ++i) {
        float t = (float)i / (float)steps;
        float val = 0.0f;
        if (lfoWave == LFO::Waveform::Sine) val = std::sin(t * juce::MathConstants<float>::twoPi);
        else if (lfoWave == LFO::Waveform::Triangle) val = 2.0f * std::abs(2.0f * t - 1.0f) - 1.0f;
        else if (lfoWave == LFO::Waveform::Saw) val = 2.0f * t - 1.0f;
        else if (lfoWave == LFO::Waveform::Square) val = t < 0.5f ? 1.0f : -1.0f;
        else val = (float)rand() / (float)RAND_MAX * 2.0f - 1.0f;

        float px = drawB.getX() + t * drawB.getWidth();
        float py = drawB.getCentreY() - val * (drawB.getHeight() * 0.45f);
        if (i == 0) p.startNewSubPath(px, py);
        else p.lineTo(px, py);
    }
    g.setColour(juce::Colours::magenta);
    g.strokePath(p, juce::PathStrokeType(2.0f));
}

void ModGraphComponent::drawRandom(juce::Graphics& g) {
    auto b = getLocalBounds().toFloat().reduced(10);
    auto graphArea = b;
    graphArea.removeFromBottom(getHeight() * 0.25f);
    auto drawB = graphArea;

    g.setColour(juce::Colours::orange.withAlpha(0.3f));
    for (int i = 0; i < 30; ++i) {
        float rh = (float)rand() / (float)RAND_MAX * drawB.getHeight();
        g.drawHorizontalLine((int)(drawB.getY() + rh), drawB.getX(), drawB.getRight());
    }
}

void ModGraphComponent::drawPlayhead(juce::Graphics& g) {
    auto b = getLocalBounds().toFloat().reduced(10, 5);
    auto graphArea = b;
    graphArea.removeFromBottom(getHeight() * 0.25f);
    auto drawB = graphArea;

    float px = drawB.getX() + phase * drawB.getWidth();
    g.setColour(juce::Colours::white.withAlpha(0.8f));
    g.drawVerticalLine((int)px, drawB.getY(), drawB.getBottom());
}

void ModGraphComponent::mouseDown(const juce::MouseEvent&) {}
void ModGraphComponent::mouseDrag(const juce::MouseEvent&) {}


void ModGraphComponent::setupAttachments(juce::AudioProcessorValueTreeState& apvts, const juce::String& prefix) {
    auto refresh = [this]() { repaint(); };
    rateSlider.onValueChange = refresh;
    phaseSlider.onValueChange = refresh;
    shapeBox.onChange = refresh;
    attackSlider.onValueChange = refresh;
    decaySlider.onValueChange = refresh;
    sustainSlider.onValueChange = refresh;
    releaseSlider.onValueChange = refresh;
    smoothSlider.onValueChange = refresh;

    if (type == Type::LFO) {
        rateSlider.setSliderStyle(juce::Slider::LinearHorizontal);
        rateSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(rateSlider);
        rateAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, prefix + "rate", rateSlider);

        phaseSlider.setSliderStyle(juce::Slider::LinearHorizontal);
        phaseSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(phaseSlider);
        phaseAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, prefix + "phase", phaseSlider);

        shapeBox.addItemList({"Sine", "Triangle", "Saw", "Square", "S&H"}, 1);
        addAndMakeVisible(shapeBox);
        shapeAttach = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, prefix + "shape", shapeBox);
    } else if (type == Type::Envelope) {
        auto setupEnv = [&](juce::Slider& s, const juce::String& pid, std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>& attach) {
            s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
            s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
            addAndMakeVisible(s);
            attach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, prefix + pid, s);
        };
        setupEnv(attackSlider, "attack", attackAttach);
        setupEnv(decaySlider, "decay", decayAttach);
        setupEnv(sustainSlider, "sustain", sustainAttach);
        setupEnv(releaseSlider, "release", releaseAttach);
    } else if (type == Type::Random) {
        rateSlider.setSliderStyle(juce::Slider::LinearHorizontal);
        rateSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(rateSlider);
        rateAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, prefix + "rate", rateSlider);

        smoothSlider.setSliderStyle(juce::Slider::LinearHorizontal);
        smoothSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(smoothSlider);
        smoothAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, prefix + "smoothness", smoothSlider);
    }
}
