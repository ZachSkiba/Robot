# System Overview

> **Status:** The architecture and safety behaviors below are design intent, not implemented or validated functionality. Current status is tracked in the root [README](../../../README.md); see [system-architecture.md](system-architecture.md) for J1-specific details and open decisions.

## Purpose
Technical, system-level view of the proposed 6-DOF robotic arm.

Unlike the README.md, which explains the project's organization and vision, this document explains:

- **The "Split-Brain" Architecture:** How non-real-time logic (Python) safely controls real-time hardware (Teensy).  
- **The Data Lifecycle:** How motion commands flow down and telemetry flows up.  
- **The Safety Layers:** Where authority resides when things go wrong.  

The architecture is provisional and may change as hardware and interface decisions are validated.

---

## System at a Glance
The intended system separates high-level planning from embedded motion execution.

- **The Brain (PC):** Proposed non-real-time host for planning and analysis.
- **The Reflex (Embedded):** Planned motion execution on a Teensy 4.1; real-time performance and safety behavior remain to be demonstrated.
- **The Contract:** A versioned command protocol is planned but not yet defined or implemented.

The intended arm controller would validate requests before motion; that behavior is not implemented.

---

## High-Level Architecture: "The Split-Brain"
The architecture is divided into four distinct domains of authority:

### 1. Strategy Layer (Planned)
- **Hardware:** PC / Laptop  
- **Software:** Python (Custom Planner + Dashboard)  
- **Role:**  
  - Generates trajectories (Inverse Kinematics, Path Planning)  
  - Visualizes telemetry in real-time  
  - Proposed analysis of telemetry and motion results; no runtime safety authority is implemented

### 2. Bridge Layer (Proposed)
- **Hardware:** ESP32-C3  
- **Software:** PlatformIO (env: comms_bridge)  
- **Role:**  
  - Proposed telemetry bridge; hardware and firmware are not present
  - Intended to keep noncritical logging separate from motion commands

### 3. Reflex Layer (Planned)
- **Hardware:** Teensy 4.1 (600 MHz)  
- **Software:** PlatformIO (env: motion_core)  
- **Role:**  
  - Target: Generate step pulses using a validated timing mechanism
  - Target: Enforce verified limits and communication-fault behavior
  - Buffering and autonomous segment execution are proposed; not implemented

### 4. Power Layer (Proposed)
- **Hardware:** Listed 24 V power supply, proposed E-stop, and candidate DM556/TMC2209 drivers
- **Role:**  
  - Planned power distribution and independent emergency-stop function
  - E-stop topology and safe stopping behavior remain unresolved

---

## Data Flow Pipeline
The system uses a **Dual-Path data model** to minimize latency while maximizing observability.

### Path A: Control (Downlink)
- **Route:** Python → USB → Teensy Ring Buffer  
- **Protocol:** Custom binary packet `<CommandID, Payload, Checksum>`  
- **Target:** Bounded command handling; protocol and timing have not been defined or tested

### Path B: Telemetry (Uplink)
- **Route:** Teensy → UART → ESP32 → Wi-Fi → Python Dashboard  
- **Content:** High-frequency state data (Position, Velocity, Error, Current)  
- **Target:** Best-effort telemetry that does not block motion; no bridge implementation exists

---

## Safety Hierarchy (The "Veto" System)
The proposed safety authority is hierarchical. None of the following responses is currently implemented or validated:

1. **Physical Layer (Highest Authority)**  
   - **Trigger:** E-Stop Button pressed  
   - **Action:** E-stop response and power/enable topology remain to be designed and tested. Removing stepper torque can allow gravity-loaded joints to move or fall; this hazard must be assessed before choosing a shutdown response.
   - **Software Override:** The physical stop must not depend solely on host or motion software; the required electrical implementation is unresolved.

2. **Reflex Layer (Firmware)**  
   - **Trigger:** Proposed watchdog, limit, or tracking fault; thresholds and detection are not implemented
   - **Action:** Safe response and stopping distance require design and verification

3. **Strategy Layer (Software)**  
   - **Trigger:** Inverse Kinematics solver fails, or collision predicted  
   - **Action:** Refuses to send the command packet

---

## Component Details

### 1. Motion Core (Teensy 4.1)
- **Step Generation:** Hardware-timer step generation is a target, not current functionality
- **Buffering:** A motion buffer is proposed; capacity and behavior have not been implemented
- **J1 design intent:** MT6701 measures output angle; a separate Hall sensor/magnet establishes the home reference. Mechanical hard stops constrain J1 to 350° total travel (nominally −175° to +175°); rehome after power loss and unwrap the MT6701 0°/360° transition.
- **Other joint sensors:** Encoder assignments and interfaces remain to be verified; do not assume six AS5600 devices.

The J1 Hall sensor is not a travel limit, hard stop, E-stop, or cable-winding safeguard. Software limits must be set inboard of the independent hard stops by a validated margin. The candidate module's output circuit and polarity must be verified and interfaced safely with 3.3 V GPIO. No J1 pin assignment or active homing firmware integration exists yet; current ROS2 homing code is hardware-independent.

### 2. Comms Bridge (ESP32-C3)
- **Isolation:** A separate bridge is proposed; fault isolation has not been demonstrated
- **Power:** Regulator and noise strategy remain to be selected and tested

### 3. Drivers & Actuators
- **J1/J4/J5:** NEMA 17 with TMC2209 driver candidates
- **J2/J3:** NEMA 23 with DM556 driver candidates
- **J6 and separate gripper:** NEMA 11 with TMC2209 driver candidates
- **J3 placement:** NEMA 23 carried by the moving arm near the J2 shoulder axis and belt-driving the elbow remotely
- **Protection:** Driver supply protection and decoupling must follow the exact driver and power-supply requirements. A blanket 100 µF-per-driver rule is not validated; component values and placement remain TBD.

---

## Evolution Model: The "Mini-Project" Pipeline
The planned validation sequence uses incremental software and Hardware-in-the-Loop (HIL) stages:

- **Mini-Project 1: Single Axis**  
  Validates the Control Path (USB → Teensy → Driver)

- **Mini-Project 2: Multi-Axis**  
  Validates the Synchronization (Kinematics match Reality)

- **Mini-Project 3: Teleop**  
  Validates the Safety Hierarchy (Human input vs. Limits)

- **Full Build:**  
  Validates the Mechanical Structure (Torque/Gravity)

---

## Guiding Principle
> "The PC requests. The Teensy decides. The Hardware enforces." — intended authority boundary, not a verified current behavior.

This separation is intended to limit host-side effects; it does not by itself establish safe operation or prevent injury or equipment damage.
