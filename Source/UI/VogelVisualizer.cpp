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

void VogelVisualizer::initialise() { 
    if (isReady.load()) return; 
    createShaders(); 
    vertices.assign(2048, Vertex()); 
    isReady.store(true); 
}

void VogelVisualizer::shutdown() { 
    isReady.store(false); 
    shader.reset(); 
}

void VogelVisualizer::setZoomMode(bool isMicro) { (void)isMicro; }
void VogelVisualizer::setShowGeometry(bool show) { (void)show; }
void VogelVisualizer::setShowGhostGrid(bool show) { (void)show; }
void VogelVisualizer::pingGeometry() {}
void VogelVisualizer::render() {
    if (!isReady.load()) return;
    using namespace juce::gl;
    auto scale = openGLContext.getRenderingScale();
    glViewport(0, 0, juce::roundToInt(scale * (float)getWidth()), juce::roundToInt(scale * (float)getHeight()));
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    
    if (shader != nullptr && shader->getProgramID() != 0) {
        shader->use(); 
        updateVertices();
        GLint posLoc = glGetAttribLocation(shader->getProgramID(), "position");
        GLint colLoc = glGetAttribLocation(shader->getProgramID(), "color");
        GLint sizeLoc = glGetAttribLocation(shader->getProgramID(), "size");
        glEnableVertexAttribArray(posLoc); 
        glEnableVertexAttribArray(colLoc); 
        glEnableVertexAttribArray(sizeLoc);
        glVertexAttribPointer(posLoc, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), &vertices[0].x);
        glVertexAttribPointer(colLoc, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), &vertices[0].r);
        glVertexAttribPointer(sizeLoc, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), &vertices[0].size);
        glEnable(GL_PROGRAM_POINT_SIZE); 
        glDrawArrays(GL_POINTS, 0, (GLsizei)vertices.size());
        glDisableVertexAttribArray(posLoc); 
        glDisableVertexAttribArray(colLoc); 
        glDisableVertexAttribArray(sizeLoc);
        glUseProgram(0);
    }
}
void VogelVisualizer::updateVertices() {
    if (!isReady.load()) return;
    auto& apvts = processor.getAPVTS();
    auto& voice = processor.getVogelVoiceManager();
    float sr = (float)processor.getSampleRate();
    if (sr <= 0.0f) sr = 44100.0f;
    float env = voice.getEnvelope();
    float time = (float)processor.getGlobalSampleCounter() / sr;
    float aspect = (float)getHeight() / (float)getWidth();
    if (aspect <= 0.0f) aspect = 1.0f;
    juce::Random rnd;

    auto getVal = [&](const juce::String& pid) -> float {
        if (auto* p = apvts.getRawParameterValue(pid)) return p->load();
        return 0.0f;
    };

    for (int l = 0; l < 4; ++l) {
        juce::String pref = "layer" + juce::String(l) + "_";
        float activePartials = getVal(pref + "density") / 512.0f * 64.0f;
        float level = getVal(pref + "output_level");
        float warp = getVal(pref + "pulse_warp");
        float morph = getVal(pref + "morph_duration") / 5000.0f;
        float speed = getVal(pref + "orbital_velocity");

        float rotDir = (l == 1) ? -1.0f : 1.0f;
        float rotOffset = time * speed * rotDir * 0.5f;

        for (int i = 0; i < 512; ++i) {
            int idx = l * 512 + i;
            if (idx >= (int)vertices.size()) continue;
            const auto& nodes_arr = processor.getLayers()[l].engine.getNodes();
            const auto& node = nodes_arr[i];
            
            float alpha = 0.0f; 
            if (i < 64) {
                float densityFade = std::clamp(activePartials - (float)i, 0.0f, 1.0f);
                alpha = (0.1f + level * 0.9f) * densityFade * env;
                if (l == 2) alpha *= (0.1f + 0.9f * voice.getLayerPAmplitude(i));
            }
            
            float shiver = 0.0f; if (l == 0) shiver = (rnd.nextFloat() - 0.5f) * morph * 0.05f;
            float x = (node.x * cosf(rotOffset) - node.y * sinf(rotOffset)) * 0.1f * aspect + shiver;
            float y = (node.x * sinf(rotOffset) + node.y * cosf(rotOffset)) * 0.1f + shiver;
            vertices[idx].x = x; 
            vertices[idx].y = y;

            float radiance = 1.0f + warp * 2.0f; 
            vertices[idx].size = 12.0f * radiance * (0.3f + 0.7f * env);
            auto color = processor.getLayers()[l].layerColor;
            vertices[idx].r = color.getFloatRed(); 
            vertices[idx].g = color.getFloatGreen(); 
            vertices[idx].b = color.getFloatBlue();
            vertices[idx].a = alpha;
        }
    }
}
void VogelVisualizer::createShaders() {
    vertexShader = "#version 120\nattribute vec2 position; attribute vec4 color; attribute float size; varying vec4 vColor; void main() { gl_Position = vec4(position, 0.0, 1.0); gl_PointSize = size; vColor = color; }";
    fragmentShader = "#version 120\nvarying vec4 vColor; void main() { vec2 c = gl_PointCoord - vec2(0.5); float d = length(c); if (d > 0.5) discard; float glow = pow(1.0 - d * 2.0, 2.0); gl_FragColor = vec4(vColor.rgb, vColor.a * glow); }";
    shader.reset(new juce::OpenGLShaderProgram(openGLContext));
    if (shader != nullptr) {
        shader->addVertexShader(vertexShader); 
        shader->addFragmentShader(fragmentShader); 
        if (!shader->link()) { 
            juce::Logger::writeToLog("Shader link error: " + shader->getLastError()); 
            isReady.store(false); 
        }
    }
}

void VogelVisualizer::mouseDown(const juce::MouseEvent& e) {
    lastClickPos = e.position.toFloat(); 
    rippleProgress = 0.0f;
    auto center = getLocalBounds().getCentre().toFloat();
    float dist = std::sqrt(std::pow(e.position.getX() - center.getX(), 2) + std::pow(e.position.getY() - center.getY(), 2)) / (std::min(getWidth(), getHeight()) * 0.5f);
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
