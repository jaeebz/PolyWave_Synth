# 🌌 PolyWave: The Stellar Synth - Manifesto & Technical Bible

## 1. Core Identity
**PolyWave** is a revolutionary rhythmic and harmonic engine based on Vogel's Phyllotaxis Model. It synthesizes geometry and sound by mapping 256 active partials (64 per layer) to the coordinates of a phyllotactic spiral, creating a "Harmonic Flower" that is physically interactive and sonically massive.

## 2. The 4-Oscillator Architecture
Each layer has an independent geometric and spectral identity:

| Layer | Name | Color | Synthesis Model | Specialized 'MORPH' Control |
| :--- | :--- | :--- | :--- | :--- |
| **K** | **Kernel** | Golden Yellow | Additive Sine / Reece Swarm | **JITTER:** +/- 200 cents Spectral Detune |
| **S** | **Shadow** | Deep Violet | Sub-Octave / Wavefolder | **MATTER:** std::tanh Soft-Saturation |
| **P** | **Pericarp** | Emerald Green | Karplus-Strong Physical Modeling | **GRAIN:** Delay Extension (up to 20x) |
| **F** | **Friction** | Mist White | Resonant Fibonacci Noise | **TURB:** Filter Resonance Jitter LFO |

---

## 3. Slider Mapping & DSP Destinations

### Global / Master Sliders (Cyan)
| Label | Action | DSP Destination | Visual Effect |
| :--- | :--- | :--- | :--- |
| **MASTER VOL** | Amplitude | Final output gain stage (before tanh limiter). | N/A |
| **FILTER** | SVF Type/Cutoff | State Variable Filter (Skew: 0.3). LP (0 to 1), HP (0 to -1). | N/A |
| **MODE** | 3-Way Mode | GONG (Strikes), DRONE (Infinite), MIDI (Standard). | Toggles tactile interaction physics. |

### Per-Layer Core Sliders
| Label | Action | DSP Destination | Visual Effect |
| :--- | :--- | :--- | :--- |
| **SIDES** | Geometric / Detune | Sets Phyllotactic Divergence (K: Reece Swarm). | Changes spiral symmetry/arms. |
| **SPEED** | Orbital Velocity | Scales global rotation and internal LFO rates. | Sets rotation direction and speed. |
| **WARP** | Timbre Morph | Additive Pulse Warp (S: Wavefolder / F: Formants). | Increases node "radiance" intensity. |
| **GRAV** | Curvature / Env | Radius Exponent / Pitch Envelope Depth. | Bends the spiral; "pops" on NoteOn. |
| **NOTE/PITCH**| Base Frequency | Master root frequency for the 64-partial cloud. | N/A |
| **DECAY** | Tail / Damping | Amplitude Release (P: Physical Damping). | Seeds drift back to center slowly. |
| **DENS** | Density | Active partial count (1 to 64). | Clips rendered seed count. |
| **LEVEL** | Gain | Layer volume + Opacity Floor logic. | Sets master transparency floor (0.2). |

---

## 4. DSP Routing & Signal Path
1. **Generation:** 4 Layers x 64 Partials = 256 Oscillators summed per sample.
2. **Smoothing:** juce::LinearSmoothedValue applied with **100ms** ramp (Phase 11 update) to eliminate zipper noise.
3. **Clamping:** Hard safety clamps (20Hz - 20kHz) on all frequency-based calculations.
4. **Per-Layer Filters:** Independent State Variable Filters (SVF) per layer (Phase 11).
5. **Master Limiter:** Final std::tanh stage at the output provides a musical ceiling (-0.1dB).

## 5. Visual Physics (The Tactile Gong)
- **Interaction:** MouseDown 'charges'; MouseUp triggers. Velocity = click duration.
- **Physics Engine:** Layer P seeds explode outward; Layer F seeds jitter for wind turbulence.
- **Bloom Sync:** Visualizer opacity and motion 1:1 reflect DSP states (Levels, Gravity bloom).