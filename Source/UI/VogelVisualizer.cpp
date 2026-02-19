/*
  ==============================================================================
    PolyPulse Project
    File: VogelVisualizer.cpp
    Tag: #CORE
  ==============================================================================
*/

#include "VogelVisualizer.h"
#include "../PluginProcessor.h"
#include <cmath>
#include <numbers>

VogelVisualizer::VogelVisualizer(PolyPulseAudioProcessor& p) : processor(p) {
    openGLContext.setContinuousRepainting(true);
    addAndMakeVisible(recenterButton);
    recenterButton.setButtonText("R");
    recenterButton.addListener(this);
    recenterButton.setColour(juce::TextButton::buttonColourId, juce::Colours::black.withAlpha(0.3f));
}

VogelVisualizer::~VogelVisualizer() { shutdownOpenGL(); }

void VogelVisualizer::initialise() {}
void VogelVisualizer::shutdown() {}
void VogelVisualizer::setZoomMode(bool isMicro) { (void)isMicro; }
void VogelVisualizer::setShowGeometry(bool show) { (void)show; }
void VogelVisualizer::setShowGhostGrid(bool show) { (void)show; }
void VogelVisualizer::pingGeometry() {}

void VogelVisualizer::render() {
    using namespace juce::gl;
    auto scale = openGLContext.getRenderingScale();
    glViewport(0, 0, juce::roundToInt(scale * (float)getWidth()), juce::roundToInt(scale * (float)getHeight()));
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); glClear(GL_COLOR_BUFFER_BIT);

    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDisable(GL_DEPTH_TEST);
    
    float aspect = (float)getHeight() / (float)getWidth();
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();

    auto& apvts = processor.getAPVTS();
    auto& voice = processor.getVogelVoiceManager();
    float sr = (float)processor.getSampleRate();
    float time = (float)processor.getGlobalSampleCounter() / sr;
    juce::Random rnd;

    glPointSize(8.0f);
    glBegin(GL_POINTS);

    for (int l = 0; l < 4; ++l) {
        juce::String pref = "layer" + juce::String(l) + "_";
        float sides = std::max(1.0f, apvts.getRawParameterValue(pref + "target_sides")->load());
        float div = juce::MathConstants<float>::twoPi / sides;
        float grav = apvts.getRawParameterValue(pref + "gravity")->load();
        float level = apvts.getRawParameterValue(pref + "output_level")->load();
        float speed = apvts.getRawParameterValue(pref + "orbital_velocity")->load();
        
        // Colors
        float rC=1.0f, gC=1.0f, bC=1.0f;
        if (l==0) { rC=1.0f; gC=0.65f; bC=0.0f; } // K
        else if (l==1) { rC=0.58f; gC=0.0f; bC=0.83f; } // S
        else if (l==2) { rC=0.0f; gC=0.78f; bC=0.47f; } // P
        else { rC=0.9f; gC=0.95f; bC=1.0f; level *= 0.7f; } // F

        glColor4f(rC, gC, bC, 0.2f + level * 0.8f);

        float rotDir = (l == 1) ? -1.0f : 1.0f;
        float rotOffset = time * speed * rotDir * 0.5f;

        for (int n = 0; n < 64; ++n) {
            float theta = (float)n * div + rotOffset;
            float radius = grav * std::sqrt((float)n) * 0.1f;
            if (l == 2) radius += voice.getBurstOffset() * 0.005f;
            
            float x = radius * std::cos(theta) * aspect;
            float y = radius * std::sin(theta);
            if (l == 3) { x += (rnd.nextFloat()-0.5f)*0.02f; y += (rnd.nextFloat()-0.5f)*0.02f; }
            
            glVertex2f(x, y);
        }
    }
    glEnd();

    // Ripple
    if (rippleProgress < 1.0f) {
        rippleProgress += 0.03f;
        float alpha = 1.0f - rippleProgress;
        float size = rippleProgress * 0.6f;
        float rx = (lastClickPos.getX() / (float)getWidth() * 2.0f - 1.0f);
        float ry = -(lastClickPos.getY() / (float)getHeight() * 2.0f - 1.0f);
        glLineWidth(2.0f); glBegin(GL_LINE_LOOP);
        glColor4f(0.0f, 1.0f, 1.0f, alpha);
        for (int i = 0; i < 32; ++i) {
            float ang = (float)i / 32.0f * 2.0f * (float)std::numbers::pi;
            glVertex2f(rx + std::cos(ang) * size * aspect, ry + std::sin(ang) * size);
        }
        glEnd();
    }
}

void VogelVisualizer::updateVertices() {}
void VogelVisualizer::createShaders() {}
void VogelVisualizer::mouseDown(const juce::MouseEvent& e) {
    lastClickPos = e.position.toFloat();
    rippleProgress = 0.0f;
    auto center = getLocalBounds().getCentre().toFloat();
    float dx = e.position.getX() - center.getX();
    float dy = e.position.getY() - center.getY();
    float dist = std::sqrt(dx*dx + dy*dy) / (std::min(getWidth(), getHeight()) * 0.5f);
    int note = 36 + (int)((1.0f - std::clamp(dist, 0.0f, 1.0f)) * 60.0f);
    processor.getVogelVoiceManager().noteOn(note, 0.5f, 0.8f);
}
void VogelVisualizer::mouseUp(const juce::MouseEvent&) { processor.getVogelVoiceManager().noteOff(); }
void VogelVisualizer::mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) {}
void VogelVisualizer::mouseDrag(const juce::MouseEvent&) {}
void VogelVisualizer::buttonClicked(juce::Button*) {}
void VogelVisualizer::paint(juce::Graphics& g) { (void)g; }
void VogelVisualizer::resized() { recenterButton.setBounds(getWidth() - 40, getHeight() - 40, 30, 30); }
void VogelVisualizer::drawGhostGeometry(int) {}
void VogelVisualizer::drawModulationBeams() {}
void VogelVisualizer::drawGeometryOverlay(int) {}
