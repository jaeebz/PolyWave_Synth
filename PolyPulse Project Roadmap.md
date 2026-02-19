PolyPulse Project Roadmap
Version: 1.0
Target Platform: VST3/Standalone Application
Primary Development AI: Gemini CLI (via MCP in Warp Terminal)
Supporting AI: Claude Desktop
Status: Phase 1 - Foundation Architecture

0. Executive Summary
PolyPulse is a revolutionary rhythmic engine that synthesizes four research trajectories (PulseWarp, Polyverse, Rhythm Lab, Beat Freak) into a unified system using Vogel's Phyllotaxis Model as its geometric/temporal coordinate system. The interface will resemble a living celestial navigation system, translating complex polyrhythmic mathematics into an intuitive, visually stunning performance instrument.

1. Core Mathematical Framework
1.1 Vogel Spiral Engine
r(n) = scale × √n
θ(n) = n × φ (where φ ≈ 137.508°)
n = node index (0 to 511)
1.2 Geometric Quantization System

Snap-to-Shape Logic: Nodes can be mathematically forced into regular polygons (triangle, square, pentagon, hexagon, octagon, dodecagon) to represent metric subdivisions
Dynamic Morphing: Real-time interpolation between geometric states for smooth metric modulation

1.3 Master Clock Architecture

Sub-sample accurate timing engine (96kHz+ internal resolution)
Independent tempo tracking per node cluster
Global quantum sync for DAW integration

Master Clock Architecture: Phase-Locked Modulation (PLM): Add a submodule to the VogelEngine.cpp that specifically handles the transitions between polygon states (e.g., morphing a 4-sided node to a 7-sided node). This ensures that when the "Metric Modulation" occurs, the audio transients don't "click" or lose phase coherence."


2. Integrated Project DNA
Source ProjectCore ContributionImplementation PriorityPulseWarpElastic time-stretching engine; radial distance controls granular playback speedPhase 1PolyversePolygon-based UI logic; multi-signature sync (3/4 + 5/8 simultaneously)Phase 1Rhythm LabStochastic gravity wells; AI-driven swing and humanization algorithmsPhase 2Beat FreakTransient aggression mapping; peak-energy detection for visual intensity feedbackPhase 2

3. Technical Architecture
3.1 Core Stack

Framework: JUCE 8.x (C++)
Build System: CMake 3.20+
Graphics Pipeline:

OpenGL 4.5+ for shader rendering
GLSL for neon bloom/glass cockpit aesthetics
Webview2 fallback for compatibility


Audio Engine:

Lock-free ring buffers for modulation
Multi-threaded DSP (separate threads for synthesis, effects, visualization)
SIMD optimization for spiral calculations



3.2 Module Structure
PolyPulse/
├── Core/
│   ├── VogelEngine.cpp          # Phyllotaxis math engine
│   ├── MasterClock.cpp          # High-res timing system
│   ├── GeometricQuantizer.cpp  # Snap-to-shape logic
├── DSP/
│   ├── GranularEngine.cpp       # PulseWarp time-stretching
│   ├── PolyrhythmGenerator.cpp  # Polyverse sync logic
│   ├── GravityWell.cpp          # Rhythm Lab stochastic system
│   ├── TransientAnalyzer.cpp    # Beat Freak aggression detection
├── UI/
│   ├── SpiralRenderer.cpp       # WebGL/OpenGL visualization
│   ├── HapticController.cpp     # Touch/gesture mapping
│   ├── PresetManager.cpp        # State management
└── Bridge/
    ├── MIDIRouter.cpp           # MIDI I/O handling
    ├── DAWSync.cpp              # Host tempo/transport sync

4. Feature List
4.1 Core Features

512-Node Vogel Spiral: Each node represents an independent rhythmic event
Radial Time Control: Distance from center = playback speed (0.1x to 4x)
Angular Rhythm Mapping: Rotation angle = temporal offset/phase
Live Geometric Morphing: Morph between 3, 4, 5, 7, 11, 12-note divisions in real-time
Multi-Layer Spirals: Up to 4 independent spiral layers (kick, snare, hi-hat, perc)

4.2 PulseWarp Integration

Warp Factor Slider: Global time-stretch multiplier (affects all nodes radially)
Elastic Subdivision: Nodes can subdivide into micro-events based on distance
Granular Synthesis Mode: Per-node sample playback with independent grain parameters

4.3 Polyverse Integration

Polygon Lock Mode: Force spiral into geometric shapes (triangle = 3/4, square = 4/4, pentagon = 5/8)
Multi-Signature Layering: Two independent time signatures running simultaneously
Harmonic Sync Points: Visual indicators where polyrhythms resolve

4.4 Rhythm Lab Integration

Gravity Wells: Drag-and-drop attractors that bend node timing (swing, shuffle, human feel)
Probability Gates: Per-node trigger probability (0-100%)
Euclidean Distribution: Automatic Bjorklund algorithm application to node clusters

4.5 Beat Freak Integration

Aggression Slider: Global intensity control (increases node jitter, velocity, timbral harshness)
Transient Heatmap: Color-coded nodes based on detected peak energy
Impact Mode: Nodes flash/scale on transient detection for visual feedback

4.6 Unique PolyPulse Features

Chaos Control: Master randomization slider affecting all probability/timing parameters
Orbital Velocity: Animate spiral rotation for evolving patterns
MIDI Learn: Map any parameter to external MIDI CC
Preset Morphing: Crossfade between two presets with interpolation


5. Signal Flow Architecture
MIDI/Audio Input
    ↓
[Master Clock Sync] ← DAW Tempo
    ↓
[Vogel Coordinate Generator] → (512 nodes @ 60fps)
    ↓
[Geometric Quantizer] → Apply polygon constraints
    ↓
[Gravity Well Processor] → Apply stochastic deviation
    ↓
[Probability Gate] → Per-node trigger decision
    ↓
┌─────────────────────────────────┐
│  Radial Distance → Playback Speed │
│  Angular Position → Phase Offset  │
│  Aggression → Velocity/Timbre     │
└─────────────────────────────────┘
    ↓
[Granular/Sample Engine] → DSP Processing
    ↓
[Transient Analyzer] → Visual feedback
    ↓
Audio Output + MIDI Out

6. UI/UX Design Specifications
6.1 Visual Aesthetic

Color Palette: Deep space black (#0a0a0f), neon cyan (#00ffff), magenta (#ff00ff), electric yellow (#ffff00)
Bloom Effect: GLSL shader-based glow on all active nodes (intensity scales with velocity)
Glass Cockpit: Semi-transparent control panels with frosted glass blur effect
Node Appearance:

Inactive: Small dim circles
Active: Pulsing rings with radial shockwave on trigger
Selected: Highlighted with orbital ring

Shader Interoperability: In the "Alien UI" section, GLSL Bloom Shaders need to accept "Beat Freak Aggression" data as a uniform variable. This allows the visual "glow" to pulse in direct response to the audio's saturation levels, rather than just being a static effect

6.2 Interaction Model

Pinch Gesture: Scale spiral (zoom in/out)
Two-Finger Rotate: Change spiral rotation speed
Single Node Drag: Adjust individual node position (updates timing)
Multi-Select: Lasso selection for batch editing
Right-Click Context Menu: Per-node sample assignment, mute, solo, delete

6.3 Control Panels (Docked Around Spiral)

Left Panel: Sample browser, waveform preview, layer selector
Right Panel: Probability/velocity curves, gravity well editor
Bottom Panel: Master controls (tempo, chaos, aggression, warp factor)
Top Panel: Preset manager, MIDI mapping, settings

6.4 Performance Features

Live Recording Mode: Tap in rhythms that auto-quantize to nearest node
Arpeggiator Mode: Nodes trigger in spiral order at variable speed
Freeze Frame: Capture current state as static pattern


7. Development Phases (GAA Protocol)
Phase 1: Foundation (/Draft) - Weeks 1-4
Gemini CLI Tasks:

 Implement VogelEngine.cpp with 512-node generation
 Build MasterClock.cpp with sub-sample accuracy
 Create GeometricQuantizer.cpp with polygon snap logic
 Establish JUCE plugin shell with basic audio I/O
 Implement basic OpenGL spiral rendering (no shaders yet)

Success Criteria: Spiral visible, nodes triggering at correct geometric positions, clean audio output
Phase 2: Integration (/Refine) - Weeks 5-8
Gemini CLI Tasks:

 Port PulseWarp granular engine to GranularEngine.cpp
 Implement Polyverse multi-signature sync in PolyrhythmGenerator.cpp
 Build Rhythm Lab gravity wells in GravityWell.cpp
 Integrate Beat Freak transient analysis in TransientAnalyzer.cpp
 Add GLSL shaders for bloom/glow effects

Success Criteria: All four legacy systems operational, visual feedback matches audio events
Phase 3: Polish (/Ship) - Weeks 9-12
Gemini CLI Tasks:

 Implement haptic/gesture controls
 Build preset management system
 Optimize rendering pipeline (target 60fps @ 4K)
 Add MIDI learn and DAW automation
 Beta testing and bug fixes

Success Criteria: Stable VST3, installer packages, documentation complete

8. Gemini CLI Workflow Integration
8.1 Context Management Strategy
Project Manifests: Each coding session begins with Gemini loading:
bashgemini context load polypulse-manifest.md
gemini context load current-phase-spec.md
```

**Tag System for Modularity:**
- `#PW` - PulseWarp legacy code
- `#PV` - Polyverse legacy code  
- `#RL` - Rhythm Lab legacy code
- `#BF` - Beat Freak legacy code
- `#CORE` - New PolyPulse core systems

### 8.2 Knowledge Graph (Shared Context Library)
Gemini maintains a central repository of reusable modules:
```
SharedModules/
├── Universal_Clock.cpp       # High-res timing (usable by all projects)
├── Geometric_Modulator.cpp   # Polygon math (shared with Polyverse)
├── Probability_Engine.cpp    # RNG system (shared with Rhythm Lab)
When updating a module, Gemini auto-generates a changelog and flags dependent projects.
8.3 Cross-Pollination Protocol
If Gemini implements a feature that could benefit sibling projects:

Tag the code with #SHARED
Update the knowledge graph manifest
Generate a diff report for Claude Desktop review


9. Success Metrics

 512 nodes rendering at 60fps minimum
 Audio latency under 5ms (RTL)
 No audio dropouts during geometric morphing
 Preset load time under 200ms
 Visual feedback synced within 1 frame of audio event
 Stable in Ableton Live, FL Studio, Logic Pro


10. Next Immediate Actions
For Gemini CLI (Priority 1):

Generate JUCE project structure with CMake build files
Implement VogelEngine.cpp with unit tests
Create stub classes for all DSP modules

For Claude Desktop (Supportive):

Review Gemini's code for architectural soundness
Suggest optimization strategies for real-time performance
Draft user documentation as features complete


Document Control:
Last Updated: January 21, 2026
Next Review: End of Phase 1 (Week 4)
Maintained By: Human + Claude Desktop + Gemini CLI

### 11. Agent Guidance for Implementation
- **Strict Compliance:** All code generated must adhere to the Vogel Spiral math outlined in Section 1.1.
- **DSP Integrity:** Use the Phase-Locked Modulation (PLM) logic for all metric transitions to ensure sample-accurate phase coherence.
- **Visual Mapping:** Ensure GLSL uniforms are correctly mapped to "Beat Freak Aggression" data for dynamic UI responses.
