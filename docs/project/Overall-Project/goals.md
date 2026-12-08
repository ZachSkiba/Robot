# Overall Project Goals

> **Status:** Aspirational planning goals, not approved safety requirements or implemented capabilities. Timing, performance, and safety objectives require requirements definition, hazard analysis, and test evidence before being treated as acceptance criteria.

---

## 1. Project Vision

Design, build, and validate a **6-DOF robotic manipulator** with documented, tested performance and safety behavior.

The project prioritizes **data integrity**, verified control timing, and systems engineering, with suitable telemetry for analysis and model validation.

### Long-Term Vision

The manipulator will:

- **Define and validate safety behavior**
  Analyze specified fault conditions, including power loss, controller failure, and foreseeable user error; verify the designed response.

- **Generate Research-Grade Data**  
  Provide clean, synchronized telemetry for system identification and digital twin validation.

- **Demonstrate a “Split-Brain” Architecture**  
  Evaluate separating high-level planning from local motion execution, with safety behavior defined and verified independently.

- **Serve as a Portfolio Masterpiece**  
  Act as verifiable proof of full-stack mechatronic engineering capability.

---

## 2. Core Objectives

### 2.1 Enforce *Safety by Design*

- Implement a **power-dominant E-Stop** system that does *not* rely on software state.
- Embed autonomous safety invariants (velocity limits, workspace bounds) directly into firmware.
- Define the fault response for each operating mode and hazard; do not assume one response is safe for every failure.

---

### 2.2 Phase-Driven Validation (The V-Model)

- Break development into explicit, verifiable phases:  
  **Dry Run → Heartbeat → Tractor → HIL**
- Require **binary exit criteria** for every phase  
  (e.g., *“Does the watchdog stop the motor within 50 ms?”*).
- Prevent **hardware debt** by refusing to advance phases until the current phase is robust.

---

### 2.3 The “ME / DS Contract”

- **Mechanical Engineering (ME)**  
  Deliver a characterized physical plant and contribute to safety analysis and verification.

- **Data Science (DS)**  
  Deliver optimized trajectories and adaptive control without risking physical hardware.

- **The Interface**  
  A strict, versioned packet protocol separating these two domains.

---

### 2.4 Real-World Robustness

- Prioritize **EMI immunity** (differential signaling, star grounding) over convenience.
- Design for **thermal stability** under continuous load (2.0 kg payload).
- Treat **noise** as a bug to be eliminated, not blindly filtered away.

---

## 3. Technical Goals

### 3.1 Software Architecture (Split-Brain)

- **Host (Python)**  
  Proposed non-real-time planner responsible for high-level motion planning.

- **Firmware (planned)**
  A local motion controller may execute validated commands; controller selection, timing, and safety behavior remain unverified.

- **Telemetry**  
  Define the required motion data, sampling, synchronization, and data-loss reporting before validation.

---

### 3.2 Hardware Architecture

- **Power and signal distribution**
  Select and verify wiring topology for the actual circuit; do not assume a topology alone eliminates ground loops.

- **Sensor Fusion**  
  Transition from single-ended feedback (Phase 1) to differential signaling (Phase 2).

- **Payload Definition**  
  Mechanical structure explicitly sized for a **2.0 kg payload** with a **1.5× safety factor**.

---

### 3.3 Data & Intelligence

- Treat the robot as a **Physical Data Generator**.
- Enable **Sim-to-Real** workflows:  
  Define comparison metrics and tolerances after the model and measurement methods are established; the former `< 5%` target is not an approved acceptance limit.
- Support future **Black-Box Controllers** (RL / AI) by sandboxing them behind firmware safety layers.

---

## 4. Documentation & Knowledge Capture

- **Resume-Driven Documentation**  
  Every major subsystem (Safety, Kinematics, Electrical) has a standalone technical write-up.

- **Incident Logs**  
  Document every *crash*, *burn*, or *magic smoke* event to trace root causes.

- **Architecture Decision Records (ADRs)**  
  Explicitly justify key choices (e.g., Teensy vs. ESP32, Differential I²C).

---

## 5. Validation & Testing Goals

- **Unit Tests**  
  Verify packet parsing and buffer logic without motors attached.

- **Integration Tests**  
  *The Shake Test* - validate connectors and EMI shielding under maximum vibration.

- **System Identification**  
  Measure and record real friction, gravity, and inertia to update the software model.

---

## 6. Scalability Goals

- **Toolhead-Agnostic Design**  
  J6 must support swappable end-effectors (Gripper, Pen, Camera, Laser) without rewiring.

- **Bus Expandability**  
  Communication bus must allow additional sensors (IMUs, load cells) without controller redesign.

---

## 7. Learning & Iteration Philosophy

- **Physics Wins**  
  If the math says the motor is too weak, buy a bigger motor.  
  Do not code around physics.

- **Data over Intuition**  
  PID tuning is validated with step-response plots, not gut feelings.

- **Refactoring Is Progress**  
  Rewriting the planner (Trapezoidal → S-Curve) is a success, not a failure.

---

## 8. Long-Term Outcomes

Upon completion, the system should:

- Execute autonomous pick-and-place tasks to a repeatability target defined and verified against project needs; `< 1 mm` remains an aspirational, unvalidated target.
- Safely detect and react to **human intrusion or collision events**.
- Serve as a proven testbed for advanced control algorithms  
  (MPC, Impedance Control).

---

## 9. Non-Goals (Explicitly Out of Scope)

- **Toy Servos**  
  No PWM hobby servos - only steppers with defined steps.

- **Blind Motion**  
  Do not enable powered motion until the required limits and fault responses are defined and validated for the intended test.

- **Wireless Control Loops**  
  No real-time PID over Wi-Fi (telemetry only).

- **“Magic” Code**  
  No libraries that have not been read and understood.

---

## 10. Guiding Principle

> **“The robot protects itself; the human protects the mission.”**  
>  
> This is a guiding aspiration, not a claim that firmware can prevent all hardware failures.

---
