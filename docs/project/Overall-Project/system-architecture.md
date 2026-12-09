# 6-DOF Robotic Arm - System Architecture

> **Status:** Proposed architecture and engineering targets only; this is not a released design or evidence of a working safety-critical system. See the root [README](../../../README.md) for implementation status.

The repository is in early development. The ROS 2 `robot_control` package contains a minimal node scaffold and hardware-independent J1 homing utilities/tests. Integrated Teensy motion firmware, an ESP32 bridge, J1 sensor wiring, pin assignments, and hardware homing are not present.

---

## 1. Robot Specifications (Comprehensive)

| Parameter | Value / Design |
|-----------|----------------|
| Hardware | Teensy 4.1 motion-controller target; ESP32-C3 telemetry bridge is a possible future subsystem |
| Firmware Architecture | Split motion/telemetry environments are proposed; not present as integrated firmware |
| Brain (Logic) | PC/Python planning is proposed; protocol and safety boundary are not implemented |
| Update Rate | 1 kHz is a target requiring measurement; no motion loop or pulse engine is implemented |
| Latency Model | USB is the proposed command path; Wi-Fi is intended for noncritical telemetry only |
| Safety System | E-stop, watchdog, and firmware limits are design requirements, not verified protections |
| Sensors | J1: MT6701 output-position encoder + separate Hall home reference; both not integrated. Mechanical hard stops limit J1 to 350° total travel |
| Motion Profile | Trapezoidal profile is a proposed initial approach; S-curve is a future option |
| Payload | 2.0 kg preliminary target; feasibility not established |

---

## 2. Mechanical Layout (Preliminary Allocation)

This preliminary motor allocation supersedes earlier motor and transmission assignments in this section. The candidate motor models, torque capability, transmissions, and placements remain to be validated; use the full-arm requirements for the current load assumptions. The gripper is a separate actuator, not a seventh joint.

| Joint | Motor | Transmission | Placement | Notes |
|-------|-------|-------------|-----------|-------|
| Base rotation (J1) | NEMA 17 | 20T/120T, 6:1 preliminary | Fixed to stationary base | HTD 3M, 405 mm × 9 mm, 135-tooth belt is a Buy-Later candidate; supplied URL identifies a 420 mm/140-tooth variant. Geometric pitch length is ~403 mm at ~83 mm center distance. Motor torque at 60 RPM is unverified |
| Shoulder (J2) | NEMA 23 | Belt-driven; 20:1 candidate | Shoulder assembly | Ratio and output capacity unverified |
| Elbow (J3) | NEMA 23 | Remote belt drive; 12:1 candidate | Moving arm near the bottom of the J2 shoulder assembly | Motor is carried by the moving arm, not the stationary base or elbow |
| Wrist articulation (J4) | NEMA 17 | Belt-driven; 12:1 candidate | Proximal forearm or near J3 | Placement and output capacity unverified |
| Wrist rotation (J5) | NEMA 17 | Belt-driven; 12:1 candidate | Proximal forearm or near J3 | Placement and output capacity unverified |
| Tool rotation (J6) | NEMA 11 | Belt-driven; 20:1 candidate | Near wrist/tool | Motor model and output capacity unverified |
| Gripper (separate actuator) | NEMA 11 | Transmission ratio TBD | Near gripper | Not counted among the six arm joints |

---

## 3. Electronics & Control (Proposed)

The following components are listed in planning documents. Exact models, interfaces, wiring, and system-level compatibility remain to be verified.

| Component | Product / Details | Critical Integration Note |
|-----------|-----------------|---------------------------|
| Master | Teensy 4.1 | Planned motion-controller candidate; power, mounting, and GPIO map TBD |
| Safety | Physical E-stop | Topology and stopping behavior are unresolved; see safety notes below |
| NEMA 23 Drivers | 2 × Tofelf DM556 listed candidates | Intended for J2/J3; exact model, current, supply, and signal compatibility need verification |
| NEMA 17/NEMA 11 Drivers | 6 × TMC2209 V1.3 listed candidates | Five proposed assignments and one spare; current and thermal compatibility need verification |
| Driver Faults | Not integrated | No fault wiring, controller input assignment, or tested response |
| Power | Mean Well LRS-350-24 listed at 24 V, 14.6 A, 350 W | Exact installed unit and system load require verification |
| Wi-Fi Power | ESP32-C3 regulator TBD | No bridge hardware or noise validation |
| Signal Integrity | Interface-specific design required | Ferrite placement/value and cable limits are not established |
| Sensor interface | Verify each selected breakout and electrical interface | MT6701 interface and Hall output/polarity are unverified; provide a 3.3 V-safe input |

---

## 4. The “Strategic” Software Pipeline

This defines the path from “Moving” → “Research Grade.”

### 1. Motion Strategy (Teensy 4.1)

**Phase 1 (MVP): Trapezoidal Ramps**  
- Candidate libraries: TeensyStep or AccelStepper; no library has been selected or integrated
- Why: Simple, mathematically cheap, robust  
- Status: Proposed profile only; not implemented or validated
- Behavior: Linear acceleration, slight jerk at start/stop  

**Proposed implementation constraints (not verified):**
- Step pulses should use a validated hardware-timer mechanism
- Keep any timing-critical interrupt work bounded and minimal
- Test buffering, timing, and underrun behavior before relying on them
- Demonstrate that host, telemetry, and sensor activity cannot violate pulse timing
- The intended controller would enforce verified velocity, acceleration, and software limits after valid referencing; this is not implemented
- J1 uses a bounded two-pass Hall homing sequence and must rehome after power loss; the MT6701 0°/360° transition must be unwrapped while tracking
- J1 hard stops independently limit travel to nominally −175° to +175°; software limits must remain inboard by a validated stopping-distance margin
- The Hall input establishes home only; it is separate from the MT6701 output angle, software travel limits, hard stops, E-stop, and watchdog

**Potential analysis outputs (not implemented):**
- Acceptable jerk proxy (from step timing variance)  
- Max allowable tracking error vs encoder  
- Thermal proxy thresholds (from current trends)  
- Vibration indicators (from micro-oscillations)  

**Phase 2 (Research): S-Curve Profiles**  
- Future option: custom 3rd-order polynomial generator; no implementation selected
- Why: Eliminates vibration for data science precision  
- Behavior: Ultra-smooth starts/stops  
- Requirement: ≥500 ms buffered motion segments resident on Teensy  

---

### 2. Sensor Strategy (Encoders)

**J1 design direction:** MT6701 measures output angle; a separate Hall sensor and rotating magnet provide the primary home reference. Independent mechanical hard stops constrain total travel to 350° (nominally −175° to +175°), and the controller rehomes after power loss. Verify the exact breakout interfaces, supply, pinout, Hall output circuit, and 3.3 V-safe input before wiring. Do not assume the MT6701 uses I²C or that all joints use the same encoder. Other joint encoder assignments remain TBD.

**Implementation status:** A hardware-independent J1 homing state machine and unit tests exist in `src/robot_control`. They do not read a physical Hall input or MT6701 and do not command a motor.

**Potential firmware requirements (not implemented):**
- I²C timeout + non-blocking reads  
- Manual SCL bus recovery on lockup  
- Encoder delta validated against expected step motion  
- Encoder failure triggers controlled deceleration and motion halt  

**Future research goal (not active): Full-State Feedback**
- Goal: Select and integrate output feedback for all six joints
- Upgrade Path: SPI or differential encoder interface  
- Goal: Real-time PID closure + backlash compensation  

**ME Owns:**  
- Bus recovery  
- Non-blocking reads  
- Failure-safe halt  

**DS Owns:**  
- Stall detection  
- Load anomaly thresholds  
- Backlash signature evaluation  
- Encoder-vs-step mismatch limits  
- Drift accumulation rules  

---

### 3. Python Strategy (The Planner)

- Protocol: Time-parameterized motion segments are proposed; no packet format is defined
- Proposed heartbeat: send at intervals no longer than 100 ms; a separate 250 ms timeout is stated in the planning constraints. Neither value is implemented or validated.

**Authority Boundary:**  
- Python may request motion  
- Teensy validates and buffers segments  
- Loss of Python prevents new motion only  
- Teensy autonomously completes or safely decelerates active motion  

**ME Owns:**  
- Packet parsing  
- Buffer validation  
- Segment rejection  
- Keep-alive enforcement  

**DS Owns:**  
- Trajectory evaluation before send  
- Trajectory classification after execution  
- Replay analysis  
- Recommendation engine  

**Explicit Boundary:**  
- Python does not merely send motion. Python certifies motion readiness and judges motion outcome.  

---

### PS5 Controller Integration

**Phase:** 3–4  

**ME Owns:**  
- Rate limiting  
- Absolute limits  
- Enforcement  

**DS Owns:**  
- Mapping strategy  
- Acceptable usage envelope  
- Disable conditions  

**Use Cases:**  
- Teleoperation for data collection  
- Baseline controller comparison  
- Safety & limit testing  
- Mode switching  

**Resume Impact:**  
- “Designed a human-in-the-loop teleoperation interface for robotic data collection”  

---

## 5. Wiring Considerations (Not a Released Wiring Specification)

### A. Power & Grounding (Star Topology)

- Proposed star point: Negative terminal (–) of the selected 24 V supply; verify the final grounding and bonding scheme
- Rules:  
  - Motor ground and logic ground meet only at the PSU  
  - Never daisy-chain grounds between drivers  
  - E-stop effect on driver enables/power to be determined from the safety analysis

### B. Signal Wiring

- Shielded twisted pair for encoders  
- Select each encoder interface before wiring; use differential/extender hardware only for confirmed long I²C runs  
- Select pull-ups and level conditioning from the verified sensor/driver interface datasheets; no universal values or wiring are established.
- All moving cables in drag chains  
- Strain relief at both ends  

---

## 6. Build Phases

**Phase 1: Dry Run (Electrical Validation)**  
- Validate controller/driver electrical interfaces before wiring
- Measure signal levels against selected device specifications; no fixed 5 V signal is assumed

**Phase 2: Heartbeat (Software Safety)**  
- Goal: Verify watchdog behavior and autonomous motion safety.  
- Flash Teensy with buffered motion engine + watchdog  
- Send motion commands from Python  
- Kill Python abruptly  
- Success: Motion completes or decelerates safely, drivers disable  
- Do not connect motors until this works  

**Phase 3: Tractor (Base Assembly)**  
- If the candidate drivers and motors are confirmed, validate their compatibility before connecting the arm
- Jog heavy loads using trapezoidal profiles  
- Check EMI resets, driver fault handling, E-Stop cut dominance  

**Phase 4: Full Integration (HIL)**  
- Connect arm, elbow encoder, and Wi-Fi bridge  
- Run sweep test logging encoder vs step position  
- Verify J2/J3 loads against final geometry, motor torque-speed curves, and belt ratings for the 2 kg payload target; do not assume a spring

**Phase 5: Advanced Control & Data Science**  
- Joint-level PID tuning  
- System identification (motor constants, friction, gear ratios, delay)  
- Trajectory optimization (lightweight, point-to-point, smooth motion)  
- Calibration pipeline (automatic homing, zero offset, repeatability testing)  
- Constraint-aware motion planning  
- Logging infrastructure & performance benchmarking  
- Motion acceptance ledger (ME/DS parity enforcement)  

---

### Wi-Fi / Antenna Notes

- Custom antennas improve signal stability, throughput, and effective latency.  
- Telemetry rate, antenna, and RF performance have not been selected or measured.
- Wired USB is still lowest-latency; Wi-Fi supplements telemetry.  

---

## Phase 0–5 Summary (Arm Only)

| Feature | Included | Phase |
|---------|----------|-------|
| PID Control | Yes | 2–3 |
| System Identification | Yes | 4–5 |
| Optimal Control | Yes | late 5 |
| Calibration Pipeline | Priority | 3–4 |
| Constraint-Aware Motion | Priority | 4–5 |
| Data Infrastructure | Priority | 3–5 |
| Benchmarking Suite | Priority | 5 |
| Model Validation | Priority | 5 |
| Teleoperation (PS5) | Yes | 3–4 |
| LiDAR (optional) | Yes | 4–5 |

**Later on:**  
- Reinforcement learning  
- High-fidelity digital twin  
- Predictive maintenance  
- Vision
