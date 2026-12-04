# Phase 0 – Assumptions & Constraints

> **Status:** Early planning draft. Statements about Teensy timing, ESP32 telemetry, safety enforcement, and deliverables are proposed assumptions, not implemented behavior or verified system requirements. Current implementation status is in the root [README](../README.md).

---

## 1. Assumptions

### General Architecture
The initial planning model assumes a distributed control topology:

- **PC (Python):** The high-level "Brain" handling kinematics, trajectory planning, and safety arbitration.  
- **Teensy 4.1:** Proposed local motion controller for step generation and acceleration handling. The 1 kHz tick and safety responsibilities are unverified proposals, not implemented guarantees.
- **ESP32-C3:** Proposed telemetry bridge with no motion authority; hardware and firmware assignment is unconfirmed.

**Proposed collaborative roles:**

- **ME (Mechanical Engineer):** Owns the physical reliability, firmware execution (Teensy), and hardware safety (E-Stop).  
- **DS (Data Scientist):** Owns the motion planning (Python), trajectory optimization, and anomaly detection algorithms.

---

### Mechanical & Physical Design
- **6-DOF Configuration:** J1–J6 are the six arm joints (Base, Shoulder, Elbow, Wrist articulation, Wrist rotation, Tool rotation); the gripper is a separate actuator.
- **J3 Motor Placement:** The NEMA 23 elbow motor is carried near the J2 axis on the moving arm assembly and drives J3 remotely by belt. No gravity-assist spring is assumed in the baseline load model.

**Transmission Realities:**

- Gear ratios are preliminary candidates, not fixed or validated. The current transmission document lists 6:1 for J1 and candidate ratios for the other joints; confirm against the final geometry and motor torque-speed data.
- Backlash is present but modeled as "zero" for initial kinematics; later added as a "noise factor" for encoder data simulation.

---

### Stepper Control & Latency
- **Discrete Time:** Motion is a series of discrete hardware timer interrupts; simulations must validate Teensy can handle step rates for 6 simultaneous axes.  
- **Buffered Execution:** Python planner must account for latency window (100–500ms buffered motion).  
- **Trapezoidal First:** Phase 0 validates trapezoidal velocity profiles (Phase 1 MVP); data structure must support S-Curve parameters (Phase 2) without breaking.

---

### Kinematics & Simulation
- **3D Space:** Verification requires 3D visualization (Matplotlib 3D, RoboDK, or Python OpenGL) to check for self-collisions in 6-DOF space.  
- **Inverse Kinematics (IK):** Analytical or robust numerical solution exists for this specific link configuration (likely a spherical wrist variant).  
- **Safety Limits:** Soft limits (software) and hard limits (physical) are distinct. Local limit enforcement during host failure is a requirement to design and verify, not current behavior.

---

## 2. Constraints

### Scope & Timebox
- **Hardware-Free Zone:** Phase 0 is strictly Calculation, Simulation, and Protocol Definition. No soldering or machining.  

**Intended deliverables (not yet verified as complete):**

- Validated DH Parameters for the 6-DOF chain  
- Defined "Motion Packet" structure  
- Simulated "Heartbeat" failure test

---

### Mechanical Constraints
- **Payload Envelope:** 2.0 kg is a preliminary payload target, not dependent on a J3 spring. Trajectories exceeding validated torque limits should be rejected by the planner.
- **Motor Limits:**  
  - J1/J4/J5 (NEMA 17)
  - J2/J3 (NEMA 23)
  - J6 and the separate gripper actuator (NEMA 11); low holding torque and no verified torque-speed curve for the cited candidate
- **Cable Drag:** Reduce effective torque due to drag chains/cabling (10–15% safety margin)

---

### Software & "Hardened" Safety Constraints
- **Heartbeat Rule (proposed):** Communication loss should trigger a defined response. Controlled deceleration and protection against continued motion are not implemented or validated.
- **Teensy Authority (proposed):** The local controller should reject commands beyond verified acceleration limits; controller firmware and limits remain unimplemented.
- **USB vs. Wi-Fi:**  
  - USB was proposed for motion commands; deterministic timing has not been established.
  - Wi-Fi was proposed for telemetry only; no interface has been selected or validated.

---

### Data & Protocol Schema
- **Packet Design:** Define and test a packet structure; the example `<SegID, Velocities, Duration>` is not a selected protocol.
- **Encoder Integration:**  
  - Phase 1: J3 feedback for stall detection  
  - Phase 2: Full 6-axis feedback  
- **Logging:** Simulation data must match hardware log format for "Sim-to-Real" validation

---

## 3. Next Steps (Phase 0 Execution)
1. Define the **DH Parameters table** for the 6 joints  
2. Write the **Python Class Structure** (e.g., `RobotController`, `TrajectoryPlanner`, `SafetyMonitor`)  
3. Simulate a `"Move J1 to 90°"` command and plot the **Trapezoidal Velocity Profile vs. Time**
