# 🌌 PolyPulse Roadmap: Phase 2 - Sonic Geometry Expansion

## 1. Core Engine & MIDI
- **Dual Mode Implementation**: Add a toggle between "Drone Mode" (current free-running) and "MIDI/Env Mode" (triggered by notes).
- **Scales & Modes**: Integrate a quantization engine for Drone mode so it stays musically "in-key".
- **Global Chaos**: Implement a "Chaos Control" that introduces non-linear jitter to the Vogel distribution.

## 2. Visual & UI Refinement
- **Dynamic Windows**: Enable Window Resizing and a dedicated Full-Screen Visualizer mode.
- **Real-time Feedback**: Update the numeric readouts next to sliders to show modulated values (real-time movement).
- **UI Alignment**: Fix the orange slider highlight bar alignment—it needs to sit perfectly over the slider range.
- **Sync Verification**: Add a visual indicator for "Sync" vs "Internal BPM" status.

## 3. The "Vogel FX" Suite (Math-Driven DSP)
- **Vogel Panning**: Use spiral coordinates to determine stereo placement.
- **Vogel Delay/Echo**: Time offsets based on node distances.
- **Vogel Arpeggiate**: A sequencer that "walks" the spiral nodes in various patterns.

## 4. Modulation & Logic
- **Random Sources**: Wire up the "Random" modulation sources to the modulation matrix.
- **Micro Mode Decay**: Implement a 0-25% decay range specifically for Micro mode.
- **Morph & Non-Classic Definition**:
    - **"Morph"**: Blend between pure Vogel timing and a quantized "Fretted" grid.
    - **"Non-Classic"**: Utilize the "Fretted" sound logic (scale-snapping) while maintaining stability.

## 5. Vogel Synthesis Research (The Signature Sound)
- **Phi-Harmonic Oscillator (Golden Additive)**: An oscillator that stacks partials based on powers of the Golden Ratio ($\phi \approx 1.618$) rather than integer harmonics.
    - *Goal*: Unique, inharmonic, metallic timbres that cannot be produced by subtractive synthesis.
- **Geometric Scan Synthesis**: A wavetable generator that maps the active $X/Y$ coordinates of the Vogel Spiral points directly into a time-domain waveform.
    - *Goal*: "Hear the shape." As the user modulates Density/Sides in the visualizer, the waveform timbre morphs instantly to match.
- **Fibonacci Resonator**: A physical modeling effect using delay lines tuned to Fibonacci sequence intervals ($1, 2, 3, 5, 8...$).
    - *Goal*: To give the "Drone" mode a resonant, acoustic body character.

## 6. Final Polish
- **Presets**: Generate a bank of "Gem-Authored" factory presets.
- **Manual**: Create a MANUAL.md explaining the unique Vogel-driven architecture.

### 🚀 Mission Profile: Phase 2 Initiation
**Recommended Priority Order:**
1. **Core Engine & MIDI** - Start with Dual Mode Implementation since we already have a bi-modal engine foundation
2. **Modulation & Logic** - Enhance the modulation matrix with Random Sources
3. **Vogel Synthesis Research** - Develop the signature sound engines that define PolyPulse 0
4. **Visual & UI Refinement** - Improve UI elements and real-time feedback
5. **Vogel FX Suite** - Develop math-driven DSP effects
6. **Final Polish** - Complete presets and documentation