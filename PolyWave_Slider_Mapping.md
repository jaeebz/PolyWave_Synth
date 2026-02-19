# 🎛 PolyWave: Slider Mapping & DSP Destinations (Phase 10 Update)

This document details the routing of every sidebar slider, including the exotic timbres added in Phase 10.

## 1. Global / Master Sliders (Cyan)
| Label | Action | DSP Destination | Visual Effect |
| :--- | :--- | :--- | :--- |
| **MASTER VOL** | Amplitude | Final output gain stage (before std::tanh limiter). | N/A |
| **FILTER** | SVF Type/Cutoff | State Variable Filter (Skew: 0.3). LP (0 to 1), HP (0 to -1). | N/A |
| **MODE** | 3-Way Mode | GONG (Strikes/Bowing), DRONE (Infinite), MIDI (Standard). | Toggles tactile interaction physics. |

---

## 2. Per-Layer Core Sliders
These sliders affect the specific spectral identity of the active layer.

| Label | Action | DSP Destination | Visual Effect |
| :--- | :--- | :--- | :--- |
| **SIDES** | Geometric / Detune | Sets Phyllotactic Divergence. **(K: Reece Detune Swarm)**. | Changes spiral symmetry/arms. |
| **SPEED** | Orbital Velocity | Scales global rotation and internal LFO rates. | Sets rotation direction and speed. |
| **WARP** | Timbre Morph | Controls additive Pulse Warp. **(S: Wavefolder / F: Formants)**. | Increases node "radiance" intensity. |
| **GRAV** | Curvature / Env | Radius Exponent. **Act as Pitch Envelope Depth**. | Bends the spiral; "pops" on NoteOn. |
| **NOTE/PITCH**| Base Frequency | Master root frequency for the 64-partial harmonic cloud. | N/A (Internal freq mapping). |
| **DECAY** | Tail / Damping | Amplitude Release. **(P: Physical Damping Control)**. | Seeds drift back to center slowly. |
| **DENS** | Density | Active partial count (1 to 64). | Clips rendered seed count. |
| **LEVEL** | Gain | Layer volume. Includes Opacity Floor logic. | Sets master transparency floor (0.2). |

---

## 3. The 'MORPH' Slider (Context-Sensitive)
Changes label and function based on layer selection.

| Layer | Label | DSP Destination | Specific Effect |
| :--- | :--- | :--- | :--- |
| **Kernel (K)** | **JITTER** | Spectral Chaos | Randomizes partial frequencies (+/- 200 cents). |
| **Shadow (S)** | **MATTER** | Saturation | Hard std::tanh drive after the Wavefolder stage. |
| **Pericarp (P)**| **GRAIN** | Delay Extension | Multiplies Karplus-Strong delay line length (up to 20x). |
| **Friction (F)**| **TURB** | Resonant Jitter | Amount of internal LFO modulation on filter cutoff. |

---

## 4. Exotic Timbre Details (New in Phase 10)
- **Reece Swarm (Layer K + SIDES):** High Sides values create aggressive beating frequencies between partials.
- **Wavefolder (Layer S + WARP):** Folds the sub-octave sine into complex 'growling' shapes.
- **Formant Shift (Layer F + WARP):** Shifts noise resonances to simulate A-E-I-O-U vowel peaks.
- **Pitch Dive (GRAVITY):** On Note-On, the pitch will 'dive' or 'rise' from the gravity offset into the target note.
- **Physical Damping (Layer P + DECAY):** High damping = Wood/Mallet; Low damping = Glass/Metal.

---
**Status:** All parameters wired and validated.
