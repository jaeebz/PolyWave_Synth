/*
  ==============================================================================
    PolyPulse Project
    File: VogelVisualizer.h
    Tag: #CORE
  ==============================================================================
*/

#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include <juce_opengl/juce_opengl.h>
#include "../Core/VogelEngine.h"

// Forward declaration
class PolyPulseAudioProcessor;

class VogelVisualizer : public juce::OpenGLAppComponent, public juce::Button::Listener {
public:
    VogelVisualizer(PolyPulseAudioProcessor& processor);
    ~VogelVisualizer() override;

    void initialise() override;
    void shutdown() override;
    void render() override;

    void paint(juce::Graphics& g) override;
    void setZoomMode(bool isMicro);
    void setShowGeometry(bool show);
    void setShowGhostGrid(bool show);
    void pingGeometry();
    void resized() override;

    // Mouse Events for Camera
    void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
    void mouseDrag(const juce::MouseEvent&) override;
    void mouseDown(const juce::MouseEvent&) override;
    void mouseUp(const juce::MouseEvent&) override;
    void buttonClicked(juce::Button*) override;

private:
    PolyPulseAudioProcessor& processor;

    juce::String vertexShader;
    juce::String fragmentShader;
    std::unique_ptr<juce::OpenGLShaderProgram> shader;

    struct Vertex {
        float x, y;
        float r, g, b, a;
        float size;
        float intensity;
    };
    std::vector<Vertex> vertices;

    juce::TextButton recenterButton;
    
    float currentZoom = 1.0f;
    float targetZoom = 1.0f;
    juce::Time mouseDownTime;
    juce::Point<float> lastClickPos;
    float rippleProgress = 1.0f;
    bool isMouseDown = false;
    bool showGeometryOverlay = false;
    bool showGhostGrid = false;
    std::atomic<float> geometryBrightness { 0.5f };
    std::atomic<bool> isReady { false };public:
    std::function<void(float, float)> onNoteTriggered;

    void createShaders();
    void updateVertices();
    void drawGhostGeometry(int layerIndex);
    void drawModulationBeams();
    void drawGeometryOverlay(int layerIndex);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VogelVisualizer)
};
