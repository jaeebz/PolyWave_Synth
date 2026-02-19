# 🌌 PolyWave: The Stellar Synth - Technical Summary

## 1. Core Identity
**PolyWave** is a revolutionary rhythmic and harmonic engine based on Vogel's Phyllotaxis Model. It synthesizes geometry and sound by mapping 256 active partials (64 per layer) to the coordinates of a phyllotactic spiral, creating a "Harmonic Flower" that is physically interactive and sonically massive.

## 2. The 4-Oscillator Architecture
The engine is composed of four specialized "Vogel Oscillators," each with independent geometric and spectral identities:

| Layer | Name | Color | Synthesis Model | Specialized 'Morph' Control |
| :--- | :--- | :--- | :--- | :--- |
| **K** | **Kernel** | Golden Yellow | Additive Sine Partials | **JITTER:** +/- 200 cents Spectral Detune |
| **S** | **Shadow** | Deep Violet | Sub-Octave Counter-Spiral | **MATTER:** std::tanh Soft-Saturation |
| **P** | **Pericarp** | Emerald Green | Tuned Delay Pluck (Karplus-Strong) | **GRAIN:** 20x Delay Extension (Sub-audio) |
| **F** | **Friction** | Mist White | Resonant Noise (Fibonacci Spacing) | **TURB:** Filter Resonance Jitter LFO |

---

## 3. DSP Routing & Signal Path
The audio path is optimized for high-fidelity spectral manipulation and CPU safety:

1. **Generation:** 4 Layers x 64 Partials = 256 Oscillators summed per sample.
2. **Smoothing:** juce::LinearSmoothedValue applied to **Sides** (50ms), **Gravity** (20ms), and **Level** (5ms) to eliminate zipper noise.
3. **Clamping:** Hard safety clamps (20Hz - 20kHz) on all frequency-based calculations to prevent mathematical explosions.
4. **Per-Layer Mixing:** Independent **LEVEL** sliders for manual spectral balancing.
5. **Master Filter:** High-quality **State Variable Filter (SVF)**:
   - **Positive Values:** Low-Pass (20kHz down to 200Hz).
   - **Negative Values:** High-Pass (20Hz up to 2kHz).
6. **Master Limiter:** Final std::tanh stage at the output provides a musical ceiling (-0.1dB) and prevents digital clipping.

---

## 4. Vogel Spiral Visualizer (The Tactile Gong)
The visualizer acts as the primary performance surface, providing a 1:1 visual representation of the DSP state:

- **Interaction:**
  - **Clickable Surface:** MouseDown 'charges' the strike; MouseUp triggers the note.
  - **Dynamic Velocity:** Velocity is determined by the duration of the click hold.
  - **Geometric Pitch:** Pitch is mapped to radial distance (Center = High harmonics, Edge = Deep fundamentals).
- **Physics Engine:**
  - **Radial Burst:** Layer P (Emerald) seeds physically explode outward on NoteOn, decaying back to the geometric center.
  - **Amplitude Pulsing:** Emerald seed size scales in real-time with the pluck's volume envelope.
  - **Turbulence Jitter:** Layer F (Mist) seeds feature randomized XY offsets to simulate wind turbulence.
  - **Interference Patterns:** Primary (K) and Shadow (S) spirals rotate in opposite directions to visualize harmonic beating.
  - **Ripple Feedback:** Generates an expanding **Cyan GL Ripple** at every tactile contact point.

---

## 5. UI Control Layout
- **Sidebar (1250px Window):** Optimized for clarity with overhead labels and a dedicated **Depth Column**.
- **Global Controls:** Master Volume, Master Filter (Cyan).
- **Performance Controls:** Sides (Divergence), Gravity (Curvature), Pulse Warp (Waveform Morph), and Decay (Envelope Release).
- **Dynamic Labeling:** The MORPH slider label updates instantly to **JITTER, MATTER, GRAIN, or TURB** based on the active layer focus.

---
**Status:** Phase 5 (Tactile Gong & Sonic Surgery) - Complete.
**Date:** 2026-02-15
