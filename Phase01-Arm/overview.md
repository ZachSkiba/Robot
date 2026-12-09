# Phase 1 - Physical Arm Build + Telemetry

**Duration:** ~3–4 weeks  
**Goal:** Build a real 3-DOF robotic arm that moves repeatably, homes safely, and logs data automatically.

> **Planning draft:** This schedule and its 3-DOF build assumptions are not implementation status or an approved hardware plan. The current repository status is in the root [README](../README.md); J1 CAD, assembly, and hardware integration have not begun.

**Phase 1 success =** hardware behaves predictably and produces clean, reliable data.

---

## Phase 1 Outcomes

- Fully assembled 3-DOF robotic arm  
- Safe homing and enforced joint limits  
- Deterministic motion execution  
- Automatic data logging (no manual timing)  
- Closed hardware ↔ software loop established  

---

## Step-by-Step Plan (With Roles)

### STEP 1.1 - Translate Simulation → Physical Design (Days 1–3)

**Together**
- Lock:
  - Link lengths (from Phase 0)
  - Joint axes
  - Mounting strategy
- Decide transmission:
  - Belts **or** gears (do not mix yet)

**Zach (DS)**
- Export Phase-0 parameters:
  - Link lengths
  - Joint limits
- Define expected joint angle ranges
- Create configuration file (JSON / YAML)

**Nicholas (MechE)**
- CAD arm links and joints
- Design motor mounts
- Design base (rigidity > aesthetics)

**Interaction**
- CAD reviewed against simulation
- Simulation updated if CAD forces changes

---

### STEP 1.2 - Mechanical Assembly (Days 4–7)

**Nicholas (Lead)**
- 3D print / fabricate links
- Assemble joints
- Install bearings / bushings
- Ensure minimal wobble

**Zach (Support)**
- Measure assembled parts (calipers)
- Verify real dimensions match model
- Update kinematics parameters if needed

**Interaction**
- Physical measurements → software updates
- Both verify joint motion feels correct

---

### STEP 1.3 - Electronics & Wiring (Days 8–10)

**Together**
- Use the planned Teensy 4.1 motion controller and ESP32-C3 telemetry bridge; confirm pin assignments from selected hardware and verified interfaces. No J1 GPIO mapping is assigned yet.

**Nicholas**
- Wire:
  - Stepper motors
  - Drivers
  - Power supply
- Physically mount electronics
- Add strain relief (important)

**Zach**
- Create wiring diagram (draw.io or paper)
- Define firmware interface:
  - Command format
  - Data format

**Interaction**
- Firmware expectations match wiring reality
- No “mystery pins”

---

### STEP 1.4 - Homing & Safety (Days 11–13)

**Together**
- Decide homing direction per joint
- Define what “zero” means

**Nicholas**
- Mount the J1 Hall sensor and rotating reference magnet; use separately specified limit hardware for other joints if required
- Design and test J1 hard stops for 350° total travel, nominally −175° to +175°
- Verify no self-collisions

**Zach**
- Implement homing logic in firmware
- Add joint limit enforcement
- Log homing data

**Interaction**
- Keep the J1 Hall home reference separate from software travel limits, mechanical hard stops, and E-stop protection
- Rehome after power loss; repeat the two-pass homing cycle to verify calibrated repeatability

---

### STEP 1.5 - Motion Execution (Days 14–17)

**Zach**
- Send joint-space commands from Python
- Implement:
  - Velocity limits
  - Simple trajectories
- Plot commanded motion

**Nicholas**
- Observe physical motion:
  - Vibrations
  - Backlash
  - Missed steps
- Suggest mechanical or speed changes

**Interaction**
- Tune motion until it is:
  - Smooth
  - Repeatable
  - Safe

---

### STEP 1.6 - Telemetry & Logging (Days 18–21)

**Together**
- Finalize data schema (from Phase 0)

**Zach**
- Implement Python logger:
  - Timestamps
  - Commanded joint angles
  - Estimated joint angles
- Auto-save data every run

**Nicholas**
- Validate:
  - Data matches physical behavior
  - Repeatability between runs

**Interaction**
- Compare plots vs real motion
- Fix mismatches early

---

### STEP 1.7 - Phase 1 Deliverables (Days 22–24)

**Together**
- README:
  - Hardware overview
  - Wiring diagram
  - Homing process
- Demo:
  - Power on
  - Home arm
  - Move to target
  - Show plots

**Result**
> “We built a robotic arm with safe control, telemetry, and repeatable motion.”

---

## Role Balance (Phase 1)

| Area                | Zach (DS) | Nicholas (MechE) |
|---------------------|-----------|------------------|
| CAD                 | - | Yes |
| Kinematics updates  | Yes | Yes |
| Wiring logic        | Yes | Yes |
| Firmware            | Yes | - |
| Mechanical tuning   | - | Yes |
| Data logging        | Yes | - |
| Validation          | Yes | Yes |

---

## Timeline Adjustment (4h/day × 5 days/week)

| Task                           | Hours Needed | Weeks | Notes |
|--------------------------------|-------------|-------|-------|
| Translate Simulation → Physical Design | 12 | 1.5 | Includes CAD review and parameter locking |
| Mechanical Assembly            | 16          | 2     | Printing/fabrication + assembly + verification |
| Electronics & Wiring           | 12          | 1.5   | Wiring, mounting, strain relief |
| Homing & Safety                | 12          | 1.5   | J1 Hall reference, joint-specific homing, software enforcement |
| Motion Execution               | 16          | 2     | Command testing, tuning, velocity limits |
| Telemetry & Logging            | 12          | 1.5   | Logger setup, schema validation, auto-save |
| Phase 1 Deliverables & Demo    | 8           | 1     | README, demo, final validation |

**Total Hours:** 88 → **Total Duration:** ~11 weeks at 4h/day combined pace  

> Note: Some tasks can overlap (e.g., logging while tuning motion) to compress the timeline slightly.