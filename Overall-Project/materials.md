# Phase 0 - Materials Checklist (Simulation & Planning Only)

## Hardware
- Laptop / desktop computer  
- Notebook + pen (for sketches & derivations)  

No physical hardware added - this is correct and intentional.

## Software
- Python (3.10+)  
- NumPy  
- Matplotlib  
- SciPy (for numerical IK / optimization)  
- Jupyter Notebook or VS Code  
- Git  
- GitHub repository

Additional items proposed for future integration:
- PySerial (MCU protocol simulation)  
- Gamepad / HID Python library (PS5 input simulation)  

## Optional / Nice to Have
- MATLAB + Simulink (for cross-checking kinematics)  
- LaTeX / Markdown editor (for documentation)  

---

# Robotic Arm Project – Phase-by-Phase Materials List

Materials, components, and tools required for the robotic arm project, organized by project phase, including mini-projects and preparatory work.

---

## Phase 0: Planning & Prototyping Mini-Projects

| Item | Quantity | Notes |
|------|---------|------|
| Project notebook / digital documentation | 1 | For design sketches, calculations, and testing logs |
| CAD software (Fusion 360 / SolidWorks / FreeCAD) | 1 | For link, joint, and gripper design |
| Arduino Mega / ESP32 | - | Removed - Phase 0 is virtual-only |
| Breadboard | - | Removed - no hardware prototyping in Phase 0 |
| Jumper wires | - | Removed - hardware-gated |
| Test servos (SG90 or similar) | - | Removed - architecture uses steppers only |
| Sensors (rotary encoder, IMU) | - | Removed - simulated sensors only |
| 3D printer / filament | - | Removed - no physical builds in Phase 0 |
| Multimeter | 1 | Optional verification tool only |
| Basic hand tools | 1 set | Optional, not required |

**Mini-projects in Phase 0:**  
- Virtual single-joint dynamics simulation (stepper model).  
- Virtual sensor feedback and logging validation.  
- FK / IK validation in simulation.  

---

## Phase 1: Mechanical Structure

| Item | Quantity | Notes |
|------|---------|------|
| 3D-printed structural components | As required | Primary structural material; material, print orientation, and load capacity require validation |
| Metal hardware and reinforcement | As required | Fasteners, inserts, shafts, and reinforcement as established by load analysis |
| Screws, nuts, washers (M3, M4) | 50+ | For joints and mounts |
| Bearings | TBD | Select from finalized joint loads and geometry |
| Shaft collars | 4–6 | Motor to joint connection |
| Freestanding base | 1 | Stability, footprint, and any ballast to be verified |
| End-effector mounting plate | 1 | Tool interface |
| 3D printer filament | 1–2 spools | Primary structural prototype material; final material and process TBD |

**Mini-projects in Phase 1:**  
- Dry-fit mechanical joints (no power).  
- Verify link alignment and tolerances.  

---

## Phase 2: Actuators & Motion Control

| Item | Quantity | Notes |
|------|---------|------|
| High-torque servos | - | Removed - not used in the current architecture |
| NEMA 23 stepper motors | 2 | J2, J3 |
| NEMA 17 stepper motors | 3 | J1, J4, J5 |
| NEMA 11 stepper motors | 2 | J6 and separate gripper actuator |
| Belt drives and pulleys | 6 sets | Preliminary belt-driven joints; profiles, dimensions, and ratios TBD |
| Gravity assist spring | Optional, TBD | Not included in the baseline load model; consider only after updated analysis |
| Motor-to-pulley hubs/couplers | TBD | Select after motor shaft and pulley interfaces are established |

**Mini-projects in Phase 2:**  
- Single-joint motion under load.  
- Thermal and current envelope validation.  

---

## Phase 3: Electronics & Control Systems

| Item | Quantity | Notes |
|------|---------|------|
| Teensy 4.1 | 1 | Planned motion-controller candidate; integration and pin map TBD |
| ESP32-C3 | 1 | Possible Wi-Fi telemetry bridge; not integrated |
| DM556 drivers | 2 | Candidate drivers for J2/J3 NEMA 23 motors |
| TMC2209 drivers | 6 | Five candidates for J1/J4/J5/J6 and gripper; one listed spare |
| Mean Well LRS-350-24 (listed) | 1 | 24 V, 14.6 A, 350 W; verify exact installed unit and system load before sizing |
| Physical E-stop (NC) | 1 | Logic-independent |
| Safety relay | 1 | Cuts EN or 24 V |
| J1 output encoder | 1 | MT6701 candidate; breakout interface, supply, and pinout TBD |
| J1 home reference | 1 Hall sensor + separate magnet | HiLetgo A3144 module candidate; verify output circuit/polarity and provide a 3.3 V-safe interface before wiring |
| Other joint encoders | TBD | Select per joint; do not assume all use the same device or interface |

**Mini-projects in Phase 3:**  
- Watchdog + heartbeat validation.  
- E-stop dominance testing.  

---

## Phase 4: Wiring & Connectivity

| Item | Quantity | Notes |
|------|---------|------|
| Shielded motor cables | As needed | Routing and shielding strategy to be verified |
| Encoder cables | As needed | Select after confirming each encoder's electrical interface and cable length |
| Differential/extender hardware | TBD | Only if selected interface and wiring length require it; do not assume J1 MT6701 is I²C |
| Ferrite beads | TBD | Select only after identifying and testing an EMI issue |
| Drag chains | 1–2 | Moving cables |
| Heat shrink tubing | 20–30 | Insulation |

**Mini-projects in Phase 4:**  
- EMI robustness testing.  
- Encoder reliability verification.  

---

## Phase 5: Tools & Assembly

| Item | Quantity | Notes |
|------|---------|------|
| Screwdrivers / hex keys | 1 set | Mechanical assembly |
| Wire strippers / cutters | 1 each | Wiring |
| Soldering iron + solder | 1 | Permanent joints |
| Calipers | 1 | Precision measurement |
| Oscilloscope (≥50 MHz) | 1 | Step timing validation |
| Bench power supply | 1 | Current-limited |
| Safety gear | As required | Mandatory |

---

## Phase 6: Software Development & Integration

| Item | Notes |
|------|------|
| VS Code + PlatformIO | Firmware |
| Python | Planning, logging, judgment |
| HID / Gamepad libraries | PS5 controller |
| NumPy / SciPy / Pandas | Metrics |
| Matplotlib / Plotly | Visualization |

**Mini-projects in Phase 6:**  
- Trajectory validation and replay.  
- Health verdict system implementation.
