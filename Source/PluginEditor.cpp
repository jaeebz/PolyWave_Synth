/*
  ==============================================================================
    PolyPulse Project
    File: PluginEditor.cpp
    Tag: #CORE
  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

PolyPulseAudioProcessorEditor::PolyPulseAudioProcessorEditor(PolyPulseAudioProcessor& p)
    : AudioProcessorEditor(p), audioProcessor(p), vogelVisualizer(p), 
      masterVolSlider(p, "master_vol"), masterFilterSlider(p, "master_filter"), levelSlider(p, "output_level"),
      sidesSlider(p, "target_sides"), morphSlider(p, "morph_duration"),
      speedSlider(p, "orbital_velocity"), warpSlider(p, "pulse_warp"),
      gravitySlider(p, "gravity"), noteSlider(p, "midi_note"), pitchSlider(p, "pitch"),
      decaySlider(p, "decay"), densitySlider(p, "density")
{

    auto& apvts = p.getAPVTS();
    addAndMakeVisible(vogelVisualizer);
    
    
    vogelVisualizer.onNoteTriggered = [this](float pitchNorm, float vel) {
        // Update the pitch parameter so the engine sees it
        if (auto* p = audioProcessor.getAPVTS().getParameter("layer0_midi_note"))
            p->setValueNotifyingHost(pitchNorm); // pitchNorm is 0-1, already mapped to r
        
        audioProcessor.triggerVogelNote(pitchNorm, vel);
    };


    addAndMakeVisible(masterVolSlider);
    addAndMakeVisible(masterFilterSlider);
    addAndMakeVisible(levelSlider);
    
    juce::String labels[] = {"K", "S", "P", "F"};
    for (int i = 0; i < 4; ++i) {
        layerButtons[i].setButtonText(labels[i]);
        layerButtons[i].setRadioGroupId(100);
        layerButtons[i].setClickingTogglesState(true);
        layerButtons[i].addListener(this);
        addAndMakeVisible(layerButtons[i]);
    }
    layerButtons[0].setToggleState(true, juce::dontSendNotification);

    
    
    
    addAndMakeVisible(modeSlider);
    addAndMakeVisible(modeLabel);
    modeLabel.setText("MODE", juce::dontSendNotification);
    modeLabel.setJustificationType(juce::Justification::centred);
    modeLabel.setFont(juce::FontOptions("Courier New", 12.0f, juce::Font::bold));
    modeLabel.setJustificationType(juce::Justification::centred);
    modeLabel.setColour(juce::Label::textColourId, juce::Colours::cyan);

    modeSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    modeSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    modeSlider.setRange(0, 2, 1);
    modeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "engine_mode", modeSlider);

    syncButton.setButtonText("SYNC");
    syncButton.setClickingTogglesState(true);
    addAndMakeVisible(syncButton);
    syncAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, "bpm_sync", syncButton);

    microButton.setButtonText("MICRO");
    microButton.setClickingTogglesState(true);
    microButton.onClick = [this]() { 
        updateDensitySliderRange(); 
        vogelVisualizer.setZoomMode(microButton.getToggleState());
    };
    addAndMakeVisible(microButton);

    classicButton.setButtonText("CLASSIC");
    classicButton.setClickingTogglesState(true);
    classicButton.onClick = [this]() { updateLayerFocus(); };
    addAndMakeVisible(classicButton);

    ghostGridButton.setButtonText("GHOST GRID");
    ghostGridButton.setClickingTogglesState(true);
    ghostGridButton.onClick = [this]() { vogelVisualizer.setShowGhostGrid(ghostGridButton.getToggleState()); };
    addAndMakeVisible(ghostGridButton);
    geomButton.setButtonText("SHOW GEOM");
    geomButton.setClickingTogglesState(true);
    geomButton.onClick = [this]() { 
        vogelVisualizer.setShowGeometry(geomButton.getToggleState());
    };
    addAndMakeVisible(geomButton);

    for (int i = 0; i < 4; ++i) { lfoPucks[i] = std::make_unique<ModSourcePuck>("LFO" + juce::String(i+1), juce::Colours::magenta); addAndMakeVisible(*lfoPucks[i]); }
    for (int i = 0; i < 2; ++i) { envPucks[i] = std::make_unique<ModSourcePuck>("ENV" + juce::String(i+1), juce::Colours::cyan); addAndMakeVisible(*envPucks[i]); }
    for (int i = 0; i < 2; ++i) { randPucks[i] = std::make_unique<ModSourcePuck>("RND" + juce::String(i+1), juce::Colours::gold); addAndMakeVisible(*randPucks[i]); }
    addAndMakeVisible(envSlot);
    addAndMakeVisible(lfoSlot);
    addAndMakeVisible(rndSlot);

    for (int i = 1; i <= 2; ++i) {
        auto env = std::make_unique<ModGraphComponent>(ModGraphComponent::Type::Envelope);
        env->setLabel("ENV " + juce::String(i));
        env->setupAttachments(apvts, "env" + juce::String(i-1) + "_");
        envSlot.addEditor("ENV" + juce::String(i), std::move(env));
        envPucks[i-1]->onClick = [this, i]() { 
            envSlot.showEditor("ENV" + juce::String(i)); 
            for (int k=0; k<2; ++k) envPucks[k]->setActive(k == (i-1));
        };
    }

    for (int i = 1; i <= 4; ++i) {
        auto lfo = std::make_unique<ModGraphComponent>(ModGraphComponent::Type::LFO);
        lfo->setLabel("LFO " + juce::String(i));
        lfo->setupAttachments(apvts, "lfo" + juce::String(i-1) + "_");
        lfoSlot.addEditor("LFO" + juce::String(i), std::move(lfo));
        lfoPucks[i-1]->onClick = [this, i]() { 
            lfoSlot.showEditor("LFO" + juce::String(i)); 
            for (int k=0; k<4; ++k) lfoPucks[k]->setActive(k == (i-1));
        };
    }

    for (int i = 1; i <= 2; ++i) {
        auto rnd = std::make_unique<ModGraphComponent>(ModGraphComponent::Type::Random);
        rnd->setLabel("RND " + juce::String(i));
        rnd->setupAttachments(apvts, "rnd" + juce::String(i-1) + "_");
        rndSlot.addEditor("RND" + juce::String(i), std::move(rnd));
        randPucks[i-1]->onClick = [this, i]() { 
            rndSlot.showEditor("RND" + juce::String(i)); 
            for (int k=0; k<2; ++k) randPucks[k]->setActive(k == (i-1));
        };
    }

    auto setupLabel = [&](juce::Label& l, const juce::String& text) {
        l.setText(text, juce::dontSendNotification);
        l.setFont(juce::FontOptions("Courier New", 12.0f, juce::Font::bold));
        addAndMakeVisible(l);
    };
    setupLabel(sidesLabel, "SIDES"); addAndMakeVisible(sidesSlider);
    setupLabel(morphLabel, "MORPH"); addAndMakeVisible(morphSlider);
    setupLabel(speedLabel, "SPEED"); addAndMakeVisible(speedSlider);
    setupLabel(warpLabel, "WARP"); addAndMakeVisible(warpSlider);
    setupLabel(gravityLabel, "GRAV"); addAndMakeVisible(gravitySlider);
    setupLabel(noteLabel, "NOTE"); addAndMakeVisible(noteSlider);
    setupLabel(pitchLabel, "PITCH"); addAndMakeVisible(pitchSlider);
    setupLabel(decayLabel, "DECAY"); addAndMakeVisible(decaySlider);
    setupLabel(densityLabel, "DENS"); addAndMakeVisible(densitySlider);

    ModDepthDial* dials[] = { &sidesDepth, &morphDepth, &speedDepth, &warpDepth, &gravityDepth, &noteDepth, &pitchDepth, &decayDepth, &densityDepth };
    for (int i = 0; i < 9; ++i) { addAndMakeVisible(*dials[i]); dials[i]->setVisible(true); }

    setSize(1250, 840);
    updateLayerFocus(); 
    
    ModulationSlider* sliders_arr[] = { &sidesSlider, &morphSlider, &speedSlider, &warpSlider, &gravitySlider, &noteSlider, &pitchSlider, &decaySlider, &densitySlider, &levelSlider, &masterVolSlider, &masterFilterSlider };
    for (auto* s : sliders_arr) {
        s->onModSourceDropped = [this, s](const juce::String& sourceID) {
            // Find target index for registry
            ModulationSlider* stack[] = { &sidesSlider, &morphSlider, &speedSlider, &warpSlider, &gravitySlider, &noteSlider, &pitchSlider, &decaySlider, &densitySlider };
            int idx = -1; for(int i=0; i<9; ++i) if(s == stack[i]) idx = i;
            if (idx == -1) return; // Only stack sliders support modulation for now

            juce::String cleanSource = sourceID.replace("MOD_SOURCE_", "");
            juce::String displayName = cleanSource;
            if (cleanSource.startsWith("LFO")) displayName = "LFO " + cleanSource.substring(3);
            else if (cleanSource.startsWith("ENV")) displayName = "ENV " + cleanSource.substring(3);
            else if (cleanSource.startsWith("RND")) displayName = "RND " + cleanSource.substring(3);
            activeSources[currentActiveLayer][idx] = displayName;
            juce::String srcTag = cleanSource.toLowerCase();
            if (srcTag.startsWith("lfo")) srcTag = "lfo" + juce::String(srcTag.substring(3).getIntValue() - 1);
            else if (srcTag.startsWith("env")) srcTag = "env" + juce::String(srcTag.substring(3).getIntValue() - 1);
            else if (srcTag.startsWith("rnd")) srcTag = "rnd" + juce::String(srcTag.substring(3).getIntValue() - 1);
            
            juce::String targets_arr[] = { "target_sides", "morph_duration", "orbital_velocity", "pulse_warp", "gravity", "midi_note", "pitch", "decay", "density" };
            juce::String pid = "layer" + juce::String(currentActiveLayer) + "_mod_" + srcTag + "_to_" + targets_arr[idx];
            if (auto* param = audioProcessor.getAPVTS().getParameter(pid)) param->setValueNotifyingHost(0.75f);
            refreshDialAttachment(s);
        };
    }
    
    masterVolAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "master_vol", masterVolSlider.getSlider());
    masterFilterAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "master_filter", masterFilterSlider.getSlider());
    
    startTimerHz(60);
}

PolyPulseAudioProcessorEditor::~PolyPulseAudioProcessorEditor() {
    stopTimer();
    masterVolAttach.reset(); masterFilterAttach.reset(); levelAttach.reset();
}

void PolyPulseAudioProcessorEditor::timerCallback() {
    ModulationSlider* sliders[] = { &masterVolSlider, &masterFilterSlider, &levelSlider, &sidesSlider, &morphSlider, &speedSlider, &warpSlider, &gravitySlider, &noteSlider, &pitchSlider, &decaySlider, &densitySlider };
    juce::String targets[] = { "master_vol", "master_filter", "output_level", "target_sides", "morph_duration", "orbital_velocity", "pulse_warp", "gravity", "midi_note", "pitch", "decay", "density" };

    for (int i = 0; i < 12; ++i) {
        float rtVal = 0.0f, rtDepth = 0.0f;
        juce::String activeSrc = sliders[i]->getActiveModSource();
        if (activeSrc.isNotEmpty()) {
            juce::String srcTag = activeSrc.toLowerCase().replace(" ", "").replace("mod_source_", "");
            if (srcTag.startsWith("lfo")) srcTag = "lfo" + juce::String(srcTag.substring(3).getIntValue() - 1);
            else if (srcTag.startsWith("env")) srcTag = "env" + juce::String(srcTag.substring(3).getIntValue() - 1);
            else if (srcTag.startsWith("rnd")) srcTag = "rnd" + juce::String(srcTag.substring(3).getIntValue() - 1);
            juce::String pid = "layer" + juce::String(currentActiveLayer) + "_mod_" + srcTag + "_to_" + targets[i];
            if (auto* param = audioProcessor.getAPVTS().getRawParameterValue(pid)) {
                rtDepth = param->load();
                if (srcTag.startsWith("lfo")) {
                    int idx = srcTag.substring(3).getIntValue();
                    rtVal = audioProcessor.getLFOs()[idx].getCurrentValue();
                }
            }
        }
        sliders[i]->setModulationValues(rtVal, rtDepth);
    }
    juce::String morphNames[] = { "JITTER", "MATTER", "GRAIN", "TURB" };
    morphLabel.setText(morphNames[currentActiveLayer], juce::dontSendNotification);
    juce::String modeName = "GONG";
    int m = (int)modeSlider.getValue();
    if (m == 1) modeName = "DRONE";
    else if (m == 2) modeName = "MIDI";
    modeLabel.setText("MODE: " + modeName, juce::dontSendNotification);

    float time = (float)juce::Time::getMillisecondCounterHiRes() * 0.001f;
    envSlot.updatePhases(time); lfoSlot.updatePhases(time); rndSlot.updatePhases(time);
    repaint();
}

void PolyPulseAudioProcessorEditor::updateLayerFocus() {
    auto& apvts = audioProcessor.getAPVTS();
    int activeIdx = 0; for (int i = 0; i < 4; ++i) if (layerButtons[i].getToggleState()) activeIdx = i;
    if (auto* p = audioProcessor.getAPVTS().getParameter("active_layer")) p->setValueNotifyingHost((float)activeIdx / 3.0f);
    currentActiveLayer = activeIdx; juce::String pPrefix = "layer" + juce::String(activeIdx) + "_";
    
    
    
    juce::Colour layerColors[] = { juce::Colours::orange, juce::Colours::darkviolet, juce::Colour::fromFloatRGBA(0.313f, 0.784f, 0.470f, 1.0f), juce::Colours::white };
    juce::Colour currentC = layerColors[activeIdx];
    
    auto updateSliderColor = [&](juce::Slider& s, juce::Colour c) {
        s.setColour(juce::Slider::thumbColourId, juce::Colours::white);
        s.setColour(juce::Slider::trackColourId, c.withAlpha(0.3f));
        s.setColour(juce::Slider::rotarySliderFillColourId, c);
        s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    };

    
    ModulationSlider* targetSliders[] = { &sidesSlider, &morphSlider, &speedSlider, &warpSlider, &gravitySlider, &noteSlider, &pitchSlider, &decaySlider, &densitySlider, &levelSlider };
    for (auto* ms : targetSliders) updateSliderColor(ms->getSlider(), currentC);
    
    // Global controls Cyan
    updateSliderColor(masterVolSlider.getSlider(), juce::Colours::cyan);
    updateSliderColor(masterFilterSlider.getSlider(), juce::Colours::cyan);

    
    levelAttach.reset(); sidesAttach.reset(); morphAttach.reset(); speedAttach.reset(); warpAttach.reset();
    gravityAttach.reset(); noteAttach.reset(); pitchAttach.reset(); decayAttach.reset(); densityAttach.reset();

    levelAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "output_level", levelSlider.getSlider());
    sidesAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "target_sides", sidesSlider.getSlider());
    morphAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "morph_duration", morphSlider.getSlider());
    speedAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "orbital_velocity", speedSlider.getSlider());
    warpAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "pulse_warp", warpSlider.getSlider());
    gravityAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "gravity", gravitySlider.getSlider());
    noteAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "midi_note", noteSlider.getSlider());
    masterFilterAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "filter", masterFilterSlider.getSlider());
    pitchAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "pitch", pitchSlider.getSlider());
    decayAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "decay", decaySlider.getSlider());
    densityAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, pPrefix + "density", densitySlider.getSlider());

    ModulationSlider* sliders[] = { &sidesSlider, &morphSlider, &speedSlider, &warpSlider, &gravitySlider, &noteSlider, &pitchSlider, &decaySlider, &densitySlider };
    for (int i = 0; i < 9; ++i) { sliders[i]->setActiveModSource(activeSources[currentActiveLayer][i]); refreshDialAttachment(sliders[i]); }
    repaint();
}

void PolyPulseAudioProcessorEditor::updateDensitySliderRange() {
    if (microButton.getToggleState()) densitySlider.setRange(1.0, 50.0, 0.01);
    else densitySlider.setRange(1.0, 512.0, 1.0);
}

void PolyPulseAudioProcessorEditor::refreshDialAttachment(ModulationSlider* s) {
    if (!s) return;
    int sliderIdx = -1;
    ModulationSlider* sliders[] = { &sidesSlider, &morphSlider, &speedSlider, &warpSlider, &gravitySlider, &noteSlider, &pitchSlider, &decaySlider, &densitySlider };
    for (int i = 0; i < 9; ++i) if (s == sliders[i]) sliderIdx = i;
    if (sliderIdx == -1) return;
    ModDepthDial* d = nullptr;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>* a = nullptr;
    juce::String targetName = "";
    if (s == &sidesSlider) { d = &sidesDepth; a = &sidesDepthAttach; targetName = "target_sides"; }
    else if (s == &morphSlider) { d = &morphDepth; a = &morphDepthAttach; targetName = "morph_duration"; }
    else if (s == &speedSlider) { d = &speedDepth; a = &speedDepthAttach; targetName = "orbital_velocity"; }
    else if (s == &warpSlider) { d = &warpDepth; a = &warpDepthAttach; targetName = "pulse_warp"; }
    else if (s == &gravitySlider) { d = &gravityDepth; a = &gravityDepthAttach; targetName = "gravity"; }
    else if (s == &noteSlider) { d = &noteDepth; a = &noteDepthAttach; targetName = "midi_note"; }
    else if (s == &pitchSlider) { d = &pitchDepth; a = &pitchDepthAttach; targetName = "pitch"; }
    else if (s == &decaySlider) { d = &decayDepth; a = &decayDepthAttach; targetName = "decay"; }
    else if (s == &densitySlider) { d = &densityDepth; a = &densityDepthAttach; targetName = "density"; }
    if (d && a) {
        a->reset();
        juce::String src = activeSources[currentActiveLayer][sliderIdx];
        if (src.isNotEmpty()) {
            juce::String tag = src.toLowerCase().replace(" ", "");
            if (tag.startsWith("lfo")) tag = "lfo" + juce::String(tag.substring(3).getIntValue() - 1);
            else if (tag.startsWith("env")) tag = "env" + juce::String(tag.substring(3).getIntValue() - 1);
            else if (tag.startsWith("rnd")) tag = "rnd" + juce::String(tag.substring(3).getIntValue() - 1);
            juce::String pid = "layer" + juce::String(currentActiveLayer) + "_mod_" + tag + "_to_" + targetName;
            *a = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getAPVTS(), pid, *d);
            d->setVisible(true); d->setAlpha(1.0f); d->setEnabled(true);
        } else { d->setVisible(false); d->setEnabled(false); }
    }
}

void PolyPulseAudioProcessorEditor::buttonClicked(juce::Button* b) {
    if (false) { updateVisibility(); resized(); }
    else if (b == &microButton) { updateLayerFocus(); }
    else { for (int i = 0; i < 4; ++i) if (b == &layerButtons[i]) { updateLayerFocus(); repaint(); return; } }
}

void PolyPulseAudioProcessorEditor::comboBoxChanged(juce::ComboBox*) {}
void PolyPulseAudioProcessorEditor::updateVisibility() {
    bool isSynth = modeSlider.getValue() > 0.5f;
    noteSlider.setVisible(!isSynth); noteLabel.setVisible(!isSynth);
    pitchSlider.setVisible(isSynth); pitchLabel.setVisible(isSynth);
    decaySlider.setVisible(isSynth); decayLabel.setVisible(isSynth);
}

void PolyPulseAudioProcessorEditor::setupSlider(ModulationSlider& s, const juce::String&) {}

void PolyPulseAudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff0a0a0f)); 
    g.setColour(juce::Colours::cyan); g.setFont(juce::FontOptions("Courier New", 16.0f, juce::Font::bold));
    g.setColour(juce::Colours::black.withAlpha(0.8f)); g.fillRect(0, 0, getWidth(), 40);
    double bpm = 120.0; if (auto* ph = audioProcessor.getPlayHead()) { if (auto pos = ph->getPosition()) { if (auto b = pos->getBpm()) bpm = *b; } }
    g.drawText("POLYWAVE - STELLAR SYNTH | BPM: " + juce::String(bpm, 1) + " | LAYER: " + audioProcessor.getLayers()[currentActiveLayer].name, 20, 0, getWidth()-40, 40, juce::Justification::left);
}

void PolyPulseAudioProcessorEditor::resized() {
    auto bounds = getLocalBounds();
    int sideBarWidth = (int)(getWidth() * 0.20f) + 50; 
    auto leftWing = bounds.removeFromLeft(sideBarWidth).reduced(5);
    auto headerArea = leftWing.removeFromTop(120);
    modeLabel.setBounds(headerArea.removeFromTop(20));
    modeSlider.setBounds(headerArea.removeFromTop(25).reduced(2, 0));
    syncButton.setBounds(headerArea.removeFromTop(35).reduced(2));
    auto btnRow = headerArea.removeFromTop(35);
    for (int i = 0; i < 4; ++i) layerButtons[i].setBounds(btnRow.removeFromLeft(btnRow.getWidth() / (4 - i)).reduced(2));
    
    auto footerArea = leftWing.removeFromBottom(150);
    ghostGridButton.setBounds(footerArea.removeFromBottom(30).reduced(2, 2));
    geomButton.setBounds(footerArea.removeFromBottom(30).reduced(2, 2));
    classicButton.setBounds(footerArea.removeFromBottom(30).reduced(2, 2));
    microButton.setBounds(footerArea.removeFromBottom(30).reduced(2, 2));

    leftWing.removeFromTop(10); 
    int dialH = 40; int gap = 5; 
    auto sliderArea = leftWing;
    auto updateRow = [&](ModulationSlider& s) {
        auto row = sliderArea.removeFromTop(dialH);
        row.removeFromLeft(10); row.removeFromRight(60);
        s.setBounds(row);
        sliderArea.removeFromTop(gap);
    };

    updateRow(masterVolSlider);
    updateRow(masterFilterSlider);
    updateRow(levelSlider);
    updateRow(sidesSlider);
    updateRow(morphSlider);
    updateRow(speedSlider);
    updateRow(warpSlider);
    updateRow(gravitySlider);
    
    {
        auto row = sliderArea.removeFromTop(dialH);
        row.removeFromLeft(10); row.removeFromRight(60);
        if (noteSlider.isVisible()) noteSlider.setBounds(row);
        else pitchSlider.setBounds(row);
        sliderArea.removeFromTop(gap);
    }
    
    updateRow(decaySlider);
    updateRow(densitySlider);

    int depthDialSize = 30;
    int dialX = sideBarWidth - 50;
    int sliderTop = 120 + 10 + 18 + (dialH + gap) * 3; 
    
    auto setDepthBounds = [&](ModDepthDial& d) {
        d.setBounds(dialX, sliderTop, depthDialSize, depthDialSize);
        sliderTop += dialH + gap;
    };

    setDepthBounds(sidesDepth);
    setDepthBounds(morphDepth);
    setDepthBounds(speedDepth);
    setDepthBounds(warpDepth);
    setDepthBounds(gravityDepth);
    if (noteSlider.isVisible()) noteDepth.setBounds(dialX, sliderTop, depthDialSize, depthDialSize);
    else pitchDepth.setBounds(dialX, sliderTop, depthDialSize, depthDialSize);
    sliderTop += dialH + gap;
    setDepthBounds(decayDepth);
    setDepthBounds(densityDepth);

    auto centerStage = bounds.removeFromLeft((int)(getWidth() * 0.55f));
    vogelVisualizer.setBounds(centerStage.reduced(10));
    geomButton.toFront(false);
    auto rightWing = bounds.reduced(5);
    int graphAreaH = rightWing.getHeight() / 3;
    auto setSlot = [&](juce::Component& slot, std::unique_ptr<ModSourcePuck>* pucks, int numPucks, juce::Rectangle<int> area) {
        auto puckArea = area.removeFromLeft(50); int puckH = 25;
        for (int i = 0; i < numPucks; ++i) if (pucks[i]) pucks[i]->setBounds(puckArea.removeFromTop(puckH).reduced(2));
        slot.setBounds(area.reduced(2));
    };
    setSlot(envSlot, envPucks, 2, rightWing.removeFromTop(graphAreaH));
    setSlot(lfoSlot, lfoPucks, 4, rightWing.removeFromTop(graphAreaH));
    setSlot(rndSlot, randPucks, 2, rightWing);
}