# Assumptions & Constraints

> **Status:** Planning draft. Numeric limits and thresholds below are assumptions or proposed targets unless verified against selected hardware, approved requirements, and test evidence. The “Hard Requirements” heading does not make these validated operating limits or authorization to run the robot.

---

## 1. Assumptions (System Modeling)

These are provisional simplifications for initial modeling and must be revisited as measurements and CAD become available.

---

### Mechanical

- **Finite Stiffness**  
  We assume links are rigid, but we acknowledge **Joint 3 (Elbow)** will exhibit elastic deflection under the **2.0 kg max load**.  
  This deflection is assumed to be repeatable (consistent hysteresis).

- **J3 Gravity Load**
  No gravity-assist spring is assumed in the preliminary load model. J3 uses a NEMA 23 carried by the moving upper-arm assembly and driven remotely by a belt. Any spring or counterbalance is optional pending updated geometry and torque analysis; it must not be used to claim motor feasibility before validation.

- **Planar Base**  
  The mounting surface is assumed to be perfectly rigid and level.  
  Any vibration is attributed to the arm itself, not the supporting structure.

---

### Electrical & Signal

- **Noisy Environment**  
  The chassis is assumed to be an EMI-hostile environment.  
  Stepper wiring may couple noise into sensor signals. No universal cable-length limit is established here; validate the selected interface and wiring.

- **Logic Isolation**  
  USB power is assumed to be noisy and electrically separate from the clean **3.3V logic rail** required by sensors.

- **Star Grounding**  
  All high-current return paths must go directly to the PSU.  
  This prevents ground bounce on the driver side from shifting logic thresholds on the **Teensy**.

---

### Control & Software

- **Host is Non-Deterministic**  
  The Python host (PC) is not real-time.  
  Packet arrival times may jitter by **±20 ms**.  
  The Teensy must buffer sufficient motion data to survive these gaps.

- **Kinematic Decoupling**  
  Do not assume the wrist assembly (**J4/J5/J6**) has negligible mass or dynamic effect. Include its components at their modeled positions in load and inertia calculations; update those calculations when CAD mass properties are available.

---

## 2. Constraints (Hard Requirements)

These are proposed constraints for engineering review. Define their verification method and confirm the applicable hardware ratings before treating them as pass/fail limits.

---

### Safety & Hardware Protection

- **Logic Voltage Cap**  
  Protect every 3.3 V controller input from overvoltage. Select level conditioning from the verified sensor/driver interface; do not infer compatibility from a product name.

- **E-Stop Authority**  
  A physical E-stop independent of host software is required, but the power/enable topology and stopping behavior remain unresolved. Removing stepper torque may allow gravity-loaded joints to move.

- **Thermal Ceiling**  
  The proposed 80 °C case-temperature / 10-minute hold criterion requires confirmation against the exact motor ratings, measurement method, and operating conditions.

---

### Electrical & Communication

- **Power Budget**  
  - 24 V DC rail
  - Mean Well LRS-350-24 is listed as 14.6 A / 350 W; verify the installed supply and load budget

- **Sensor Interface**  
  For encoder wiring beyond the validated range of the selected interface, evaluate:
  - Differential I²C (**PCA9615 / LTC4311**), or  
  - **RS-485**

  Cable type and maximum length must be established from the selected interface and bench measurements. The MT6701 interface is not yet confirmed.

- **Heartbeat Timeout (proposed)**
  If the Teensy does not receive a valid **Keep Alive** packet from Python within **250 ms**,  
  it should request a defined fault response. The timeout and response are not implemented or validated.

---

### Real-Time Performance

- **Tick Rate (target)**
  A ≥ 1 kHz motion-planning tick is proposed; measure timing and workload on the selected controller.

- **Step Generation (target)**
  Hardware-timer step generation is proposed. Verify timing and establish an acceptable jitter threshold; the following remains an unverified target:
  \[
  < 1\ \mu s
  \]

- **Latency Budget**
  - USB round-trip: **< 5 ms (average)**
  - Wi-Fi telemetry: **< 50 ms**  
    *(Acceptable for data only - forbidden for control loops)*

---

### Motion & Physics

- **Payload Envelope**  
  - 2.0 kg dynamic payload  
  - Within a **500 mm reach from the J1 axis to the tool center point**

- **Velocity & Acceleration Limits**
  - Max joint velocity: **60°/sec** (hard safety cap)
  - Max acceleration:
    **60°/sec² preliminary target**, subject to the *slip threshold*
    \[
    \text{Required torque} < 80\% \text{ of motor pull-out torque}
    \]

- **Motion Profile**
  - **Phase 1:** Trapezoidal (infinite jerk acceptable)
  - **Phase 2:** S-curve (finite jerk required for data validity)

---

## 3. Operational Boundaries

Explicit behaviors the system **does not** support.

- **No Collision Detection (Phase 1)**  
  The robot assumes the workspace is empty.  
  It will not stop upon impact unless encoder deviation triggers a **Stall Fault**.

- **No Hot-Plugging**  
  Motors must **not** be connected or disconnected while the **24V rail is live**.  
  Doing so risks immediate driver destruction.

- **No Waterproofing**  
  The system is rated **IP20** - indoor / laboratory use only.

---
