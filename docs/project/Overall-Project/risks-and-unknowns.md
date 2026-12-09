# Risks and Unknowns

**Context:** Aligned to the Split-Brain architecture  
**Purpose:** Captures the specific engineering gambles inherent in the architecture. These are not bugs; they are the constraints we have chosen to accept.

---

## 1. Mechanical & Thermal Risks

### 1.1 Motor Torque and Thermal Capacity

**Risk:**
The motor allocation is preliminary, and exact models, torque-speed curves, rotor inertias, duty-cycle ratings, and inventory status are not confirmed. Holding-torque listings do not establish the torque available at the required joint speed.

**Context:**  
The preliminary allocation is NEMA 17 at J1/J4/J5, NEMA 23 at J2/J3, and NEMA 11 at J6 plus the separate gripper. Printed structural parts are near the motors and transmissions.

**Impact:**
- A motor may miss steps, overheat, or fail to meet the payload and speed targets.
- Motor heat and transmitted loads may exceed printed-part capability.

**Mitigation:**
- Obtain exact motor and driver data, including torque-speed and thermal ratings.
- Validate the intended speed, acceleration, duty cycle, and payload with measured temperatures before claiming feasibility.
- Select structural materials and any cooling from measured loads and temperatures, not assumed thresholds.

---

### 1.2 J3 Remote Belt Drive and Motor Placement

**Risk:**  
The J3 NEMA 23 is mounted on the moving upper-arm assembly near J2 and drives the elbow remotely. Its preliminary center of mass is assumed 75 mm from J2, pending CAD.

**Impact:**
- The assumed location affects J2 gravity torque and J1/J2 inertia.
- Belt routing, tension, compliance, alignment, and service access may constrain the intended placement.

**Mitigation:**
- Confirm the motor center of mass in CAD and update the load calculations.
- Validate the belt path, tensioning access, support loads, and J3 output torque before selecting hardware.
- Do not assume a spring or counterbalance; treat it as an option only if later analysis supports it.

---

### 1.3 Belt Compliance and Positioning Error

**Risk:**  
All joints are preliminarily belt-driven, but belt profile, dimensions, pulley ratios, and stiffness have not been selected or validated.

**Impact:**
- Compliance, backlash, tooth loading, or poor tension may prevent the ±1° preliminary positioning target or cause tooth skipping.

**Mitigation:**
- Select belts and pulleys from manufacturer load ratings after motor/output torque and speed requirements are established.
- Measure output-side backlash and deflection on the assembled joints; do not infer accuracy from motor step resolution.

---

## 2. Electrical & Signal Integrity Risks

### 2.1 I²C Bus Capacitance (The “Long Wire” Problem)

**Risk:**  
The earlier architecture proposed distributed AS5600 encoders over I²C. J1 now has a preliminary MT6701 output encoder and separate Hall home reference; their exact breakout interfaces are unverified, and other joint encoder assignments remain open. Cable length and signaling cannot be approved until the selected interfaces and wiring are characterized; no universal I²C cable limit is established here.

**Impact:**
- Signal reflections or capacitance can lock the bus (SDA stuck low).
- Phantom sensor readings.

**Mitigation:**
- Select the physical interface for each actual encoder before designing the bus; do not assume MT6701 uses I²C.
- If an I²C interface and long run are selected, validate bus capacitance and signal integrity; consider a suitable extender only after confirming compatibility.
- Begin at a conservative clock rate and verify signal integrity on the assembled wiring.

### 2.2 J1 Hall Interface, Homing, and Mechanical Stops

**Risk:**  
The candidate HiLetgo A3144 module listing is labeled 5 V, but its output stage, pull-up, pinout, and active polarity are not verified. Hall repeatability depends on magnet orientation, air gap, threshold, approach direction, and mounting stiffness. The proposed hard stops and their attachments are not yet designed or validated.

**Impact:**
- An unverified module output could expose a 3.3 V controller input to an unsafe voltage.
- Poor sensor or stop design could cause failed homing, inaccurate zeroing, or mechanical damage during overtravel.
- Inadequate software stopping margin could cause routine contact with the hard stops.

**Mitigation:**
- Verify the actual module circuit and use a 3.3 V-safe electrical interface; configure polarity from bench measurements.
- Calibrate Hall repeatability experimentally using the selected approach direction and verify the full two-pass homing sequence.
- Mechanically constrain total travel to 350° (nominally −175° to +175°), validate stop strength, and set software limits inboard by the measured stopping-distance and tolerance margin.
- Use the calibrated home offset with the absolute MT6701 reading to select a safe homing direction after power loss; do not make a blind fixed-direction sweep that could reach a hard stop.
- Rehome after power loss; unwrap the MT6701 0°/360° transition and invalidate tracking on encoder discontinuity.
- Keep Hall homing separate from hard stops, E-stop, watchdog, and cable management.

---

### 2.3 Ground Loops in the “Star” Topology

**Risk:**  
High-current devices (NEMA 23) and sensitive logic (Teensy/ESP32) share a single PSU.

**Impact:**
- Motor acceleration causes voltage dips that reset the ESP32 (brownout).
- Ground noise injects false steps into motor drivers.

**Mitigation:**
- **Strict Wiring:** Power and ground wires go from *component → PSU terminal*. Never daisy-chain.
- **Supply Decoupling:** Select protection and decoupling from the exact driver and power-supply requirements. The earlier blanket 100 µF-per-driver value is unverified and is not a released requirement.

### 2.4 E-Stop and Loss of Holding Torque

**Risk:**
The E-stop circuit and its effect on driver enables or motor supply have not been selected. Removing stepper torque can allow a gravity-loaded shoulder or elbow to move or fall; simply describing power removal as safe does not establish a safe stop.

**Mitigation:**
Define the hazard and required stopping behavior for each joint, including power loss and E-stop. Select and verify the electrical and mechanical response before powered arm tests. Do not treat the J1 Hall home reference as an E-stop or physical travel limit.

---

## 3. “Split-Brain” Control Risks

### 3.1 Python ↔ Teensy Synchronization

**Risk:**  
The PC (Python) plans trajectories; the Teensy executes them. Windows/Python is not real-time.

**Impact:**
- **Buffer Underrun:** Python garbage collection pauses can starve the Teensy of motion segments.
- **Latency Jitter:** Python-side timestamps may not align with physical execution.

**Mitigation:**
- **Deep Buffering:** Teensy must hold **≥ 500 ms** of motion segments.
- **Keep-Alive Protocol:** Heartbeat system ensures safe halt if Python crashes.

---

### 3.2 The “Blind” Motion Planner

**Risk:**  
Phase 1 uses open-loop stepping. The Teensy assumes the motor moved as commanded.

**Impact:**
- Missed steps permanently offset internal state until re-homing.
- Robot may collide with physical stops while believing it is safe.

**Mitigation:**
- **Encoder Truth:** Monitor encoders even if not used for closed-loop control.
- **Deviation E-Stop:** If  
  \[
  |\text{Encoder Angle} - \text{Step Angle}| > \text{Threshold}
  \]  
  → **HALT immediately**.

---

## 4. Data Science & Validation Risks

### 4.1 Timestamp Drift

**Risk:**  
Telemetry from Wi-Fi (ESP32) and USB (Teensy) creates two independent timelines.

**Impact:**
- Impossible to correlate voltage spikes (Teensy) with disconnect events (ESP32).

**Mitigation:**
- **Master Clock:** `Teensy micros()` is the single source of truth.
- ESP32 packets must be timestamped by the Teensy before transmission.

---

### 4.2 “Over-Fitting” to Hardware Flaws

**Risk:**  
DS may optimize trajectories that work only on this exact robot configuration.

**Impact:**
- A fragile “golden sample” controller that fails with minor mechanical changes.

**Mitigation:**
- **Vary Parameters:** Run tests across different payloads and speeds to ensure robustness.

---

## 5. Unknown Unknowns

- **EMI vs Wi-Fi:** Will NEMA 23 coils act as antennas and jam ESP32 Wi-Fi?
- **PS5 Controller Safety:** Can a user issue commands faster than the arm structure and belt transmissions can safely tolerate?

---

## Risk Management Strategy

**“Fail Fast, Fail Cheap”**

- **Phase 0 (Virtual):**  
  If Python logic cannot handle a simulated buffer underrun, **do not power the system**.

- **Phase 1 (Electrical):**  
  If the I²C signal looks messy on an oscilloscope, **do not mount the encoders**.

- **Phase 3 (Tractor):**  
  If motor heat exceeds the verified material limit, **revise the mount material or cooling before full arm assembly**.
