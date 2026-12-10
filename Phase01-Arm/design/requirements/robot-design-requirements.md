## Phase 1 — Establish the Complete Robot's Design Requirements

**Objective:** Establish the overall robot configuration, operating requirements, and preliminary mass budget before detailed J1 CAD design.

---

### Step 1. Define the Robot Configuration

The robot uses a six-degree-of-freedom articulated arm with a freestanding base and a two-finger parallel gripper. The six joints control the position and orientation of the end effector. The gripper has a separate seventh actuator for opening and closing its fingers; it is not counted as an additional positioning DOF.

#### 1.1 Joint Configuration

| Joint | Function | Axis Orientation |
| :--- | :--- | :--- |
| **J1** | Base rotation (yaw) | Vertical |
| **J2** | Shoulder pitch | Horizontal |
| **J3** | Elbow pitch | Parallel to J2 |
| **J4** | Wrist pitch | Horizontal wrist axis |
| **J5** | Wrist yaw | Second wrist articulation axis, nonparallel to J4 |
| **J6** | Wrist roll | Approximately along the tool centerline |
| **Gripper actuator** | Opens and closes the two fingers | Drives the gripper mechanism; separate from the six arm joints |

J4 and J5 provide two independent wrist articulation motions. J6 rotates the tool about its longitudinal axis. The exact wrist-axis locations and orientations will be established in Autodesk Inventor. Ideally, the wrist axes will be arranged to provide independent orientation control without unnecessary offsets or interference.

#### 1.2 Overall Design Targets

| Parameter | Preliminary Target |
| :--- | :--- |
| **Positioning joints** | 6-DOF articulated |
| **Gripper** | Two-finger parallel gripper with separate actuator |
| **Reach** | Approximately 500 mm, J1 axis to tool center point (TCP), fully extended |
| **Payload** | 2 kg |
| **J1 motor** | NEMA 17 |
| **J1 reduction** | 6:1 preliminary candidate (20T/120T); not validated |
| **Transmission** | Belt-driven joints |
| **Construction** | Primarily 3D-printed components with metal hardware |
| **Base** | Freestanding, suitable for table or floor mounting |
| **Gripper motor** | Separate NEMA 11 |

#### 1.3 Preliminary Link Dimensions

| Section | Preliminary Length |
| :--- | :--- |
| **Base-to-shoulder offset** | 50 mm |
| **Upper arm (J2–J3)** | 200 mm |
| **Forearm (J3–wrist)** | 175 mm |
| **Wrist and tool allowance** | 75 mm |
| **Total nominal reach** | 500 mm |

The reach is measured from the J1 rotation axis to the TCP. The shoulder-to-TCP distance is therefore approximately 450 mm.

These dimensions are initial packaging targets and will be refined as the joint geometry and assemblies are developed in CAD.

#### 1.4 Preliminary Motor Allocation and Placement

These are preliminary selections, not validated final motor sizes.

| Joint / Actuator | Function | Preliminary Motor | Candidate Driver | Preliminary Placement |
| :--- | :--- | :--- | :--- | :--- |
| **J1** | Base rotation | NEMA 17 | TMC2209 | Fixed to stationary base; drives rotating J1 assembly by belt |
| **J2** | Shoulder pitch | NEMA 23 | Tofelf DM556 | At shoulder assembly |
| **J3** | Elbow pitch | NEMA 23 | Tofelf DM556 | Carried by moving upper-arm assembly near the shoulder; drives J3 remotely by belt |
| **J4** | Wrist pitch | NEMA 17 | TMC2209 | At or near J4, pending packaging |
| **J5** | Wrist yaw | NEMA 17 | TMC2209 | At or near J5, pending packaging |
| **J6** | Wrist roll | NEMA 11 | TMC2209 | At or near J6, pending packaging |
| **Gripper** | Opens/closes two fingers | NEMA 11 | TMC2209 | Mounted at or near the gripper mechanism |

The extra NEMA 17 is assigned to J5 to provide more available torque for wrist yaw. The NEMA 11 motors are assigned separately to J6 wrist roll and gripper actuation. The gripper NEMA 11 is not one of the six positioning joints.

Mount the J3 motor as close to the J2 axis as practical, but do not model its center of mass directly on the axis. Until CAD locates it, use a preliminary center of mass 75 mm from the J2 axis along the upper-arm direction. The motor is supported by the moving arm, not by the stationary base. Confirm belt routing, tensioning access, clearance, and serviceability in CAD.

#### 1.5 Candidate Motor and Driver Information

The following values are preliminary candidate listing specifications. Confirm the exact motor models and revisions before using them as final design inputs.

| Motor Allocation | Candidate Model and Listing Data | Candidate Driver | Remaining Checks |
| :--- | :--- | :--- | :--- |
| **J1, J4, J5 — NEMA 17** | STEPPERONLINE 17HS19-2004S; $0.59\text{ N}\cdot\text{m}$ holding torque, $2.0\text{ A/phase}$, $390\text{ g}$ | BIGTREETECH TMC2209 V1.3 | Confirm exact units; verify continuous driver current, cooling, and 24 V torque-speed performance |
| **J2, J3 — NEMA 23** | STEPPERONLINE 23HS45-4204S; $3.0\text{ N}\cdot\text{m}$ holding torque, $4.2\text{ A/phase}$, approximately $1.68\text{ kg}$ | Tofelf DM556 | Verify motor revision, driver current settings, and performance on the 24 V supply |
| **J6 and gripper — NEMA 11** | YEJMKJ, ASIN B0FHHSVXQ7; $0.080\text{ N}\cdot\text{m}$ holding torque, $0.8\text{ A/phase}$, $115\text{ g}$ | BIGTREETECH TMC2209 V1.3 | Confirm exact units and verify torque-speed performance for wrist roll and gripper operation |

The NEMA 11 listing specifies $8\text{ N}\cdot\text{cm}$ ($0.080\text{ N}\cdot\text{m}$) holding torque, not $0.233\text{ N}\cdot\text{m}$. Its listed 0–600 RPM operating range is not a torque-speed curve and does not establish usable torque at those speeds.

The supplied NEMA 17 torque-speed curve is reported at 24 V and 2 A/phase. The NEMA 23 curve is reported at 36 V and 4.2 A/phase. Since the current system supply is 24 V, the 36 V NEMA 23 curve does not establish performance with the proposed supply.

Other supplied listing values include:
* **NEMA 17:** $1.4\ \Omega$ phase resistance and $3.0\text{ mH}$ inductance $\pm 20\%$.
* **NEMA 23:** Approximately $0.88\text{–}0.90\ \Omega$ phase resistance and $3.4\text{–}3.8\text{ mH}$ inductance $\pm 20\%$.
* **NEMA 11:** $6.1\ \Omega$ phase resistance and $4.2\text{ mH}$ inductance $\pm 20\%$.

NEMA 23 rotor-inertia values differ between available references. Verify the exact motor revision and datasheet before using those values in the final dynamic model.

#### 1.6 Driver and Power-Supply Architecture

| Component | Preliminary Selection | Considerations |
| :--- | :--- | :--- |
| **NEMA 17 / NEMA 11 drivers** | 5 × BIGTREETECH TMC2209 V1.3 | NEMA 11 current requirement is within the intended driver range. NEMA 17 operation at 2.0 A/phase requires verification of module cooling and continuous current capability. |
| **NEMA 23 drivers** | 2 × Tofelf DM556 | Verify the actual current-selection table and compatibility with the 4.2 A/phase motors. |
| **Power supply** | Mean Well LRS-350-24 | 24 V, 14.6 A, 350 W |

The user has six TMC2209 modules and two Tofelf DM556 drivers. The proposed allocation uses five TMC2209 modules and both DM556 drivers, leaving one TMC2209 module available as a spare.

The Tofelf DM556 is the selected driver model; do not substitute DM556T specifications without confirming that they apply to the actual hardware. Its stated 24–50 V input range places the 24 V supply at the lower end of its operating range.

The 350 W power supply must be checked against the combined electrical demand, operating duty cycle, and expected number of simultaneously active motors. Motor phase current should not be directly summed and treated as power-supply input current. Verify the complete electrical configuration before finalizing the power system.

#### 1.7 Preliminary Motor Mass Budget

The motor masses below use the candidate listing values. The actual installed motor masses must be confirmed.

| Joint / Actuator | Motor | Budget Mass | Basis / Status |
| :--- | :--- | :--- | :--- |
| **J1** | NEMA 17 | 0.390 kg | Candidate 17HS19-2004S listing |
| **J2** | NEMA 23 | 1.68 kg | Approximate candidate 23HS45-4204S listing |
| **J3** | NEMA 23 | 1.68 kg | Approximate candidate 23HS45-4204S listing |
| **J4** | NEMA 17 | 0.390 kg | Candidate 17HS19-2004S listing |
| **J5** | NEMA 17 | 0.390 kg | Candidate 17HS19-2004S listing |
| **J6** | NEMA 11 | 0.115 kg | Candidate YEJMKJ listing |
| **Gripper** | NEMA 11 | 0.115 kg | Candidate YEJMKJ listing |
| **Motor subtotal** | | **4.76 kg** | Preliminary motor budget |

---

### Step 2. Establish the Arm's Mass Estimates

Initial allowances are design targets to validate and update in Autodesk Inventor using assigned material properties. They are not final mass predictions.

#### 2.1 Preliminary Mass Budget

| Component | Estimated Mass | Basis |
| :--- | :--- | :--- |
| **J1 motor (NEMA 17)** | 0.390 kg | Candidate listing mass |
| **J2 motor (NEMA 23)** | 1.68 kg | Approximate candidate listing mass |
| **J3 motor (NEMA 23)** | 1.68 kg | Approximate candidate listing mass |
| **J4 motor (NEMA 17)** | 0.390 kg | Candidate listing mass |
| **J5 motor (NEMA 17)** | 0.390 kg | Candidate listing mass |
| **J6 motor (NEMA 11)** | 0.115 kg | Candidate listing mass |
| **Gripper actuator (NEMA 11)** | 0.115 kg | Candidate listing mass |
| **Upper arm structure** | 0.50 kg | Allowance / Inventor CAD |
| **Forearm structure** | 0.40 kg | Allowance / Inventor CAD |
| **J1 mechanical assembly** | 0.60 kg | Allowance / CAD |
| **J2 mechanical assembly** | 0.40 kg | Allowance / CAD |
| **J3 mechanical assembly** | 0.30 kg | Allowance / CAD |
| **J4 mechanical assembly** | 0.20 kg | Allowance / CAD |
| **J5 mechanical assembly** | 0.15 kg | Allowance / CAD |
| **J6 mechanical assembly** | 0.15 kg | Allowance / CAD |
| **Two-finger gripper mechanism** | 0.35 kg | Provisional estimate / CAD; excludes its NEMA 11 motor |
| **Wiring and cables** | 0.25 kg | Allowance |
| **Wood base plate** | 1.50 kg | Provisional estimate |
| **Estimated robot mass** | **9.56 kg** | Preliminary estimate |
| **Payload** | 2.00 kg | Design target |
| **Estimated loaded mass** | **11.56 kg** | Preliminary estimate |

The non-motor allowances total 4.80 kg. The motor subtotal is 4.76 kg.

Estimated unloaded mass:
$$m_{\text{robot}} = 4.80 + 4.76 = 9.56\text{ kg}$$

Estimated loaded mass:
$$m_{\text{loaded}} = 9.56 + 2.00 = 11.56\text{ kg}$$

These totals assume the 0.35 kg gripper allowance excludes the separate NEMA 11 gripper motor. Motor brackets, pulleys, belts, bearings, fasteners, and other transmission hardware must be included in the mechanical assembly allowances or added when CAD mass properties become available.

#### 2.2 Mass-Distribution Considerations

* **J1 axis vs. payload:** J1 rotates about a vertical axis, so payload weight does not produce direct gravity torque about J1. However, mass distribution governs J1 rotational inertia, bearing loads, and base overturning moment.
* **Upstream loading:** J2 and J3 must support the mass of downstream links, motors, wrist components, gripper, and payload.
* **Wrist mass:** The J4, J5, and J6 motors and the separate gripper NEMA 11 add mass to the wrist assembly. Their locations must be included in the upstream J2–J5 load calculations.
* **Freestanding stability:** Size the base footprint and mass using the combined center of mass in the worst-case reach configuration to prevent tipping.
* **CAD verification:** Replace preliminary mass allowances with Inventor assembly mass properties as components are modeled.

---

### Step 3. Establish Operating Requirements

Define preliminary operating conditions so motors, transmissions, bearings, and structural components can be sized for both static and dynamic loads. Unverified values remain provisional and can be revised as the design develops.

#### 3.1 Preliminary Operating Requirements

| Parameter | Preliminary Requirement |
| :--- | :--- |
| **Maximum joint speed** | $60^\circ/\text{s}$ |
| **Desired angular acceleration** | $60^\circ/\text{s}^2$ |
| **Expected duty cycle** | 25% intermittent operation |
| **Positioning accuracy** | $\pm 1^\circ$ at each positioning joint output |
| **Maximum allowable deflection** | 5 mm at TCP under rated static payload |
| **Payload** | 2 kg |
| **Maximum reach** | 500 mm |
| **J1 rotation** | $350^\circ$ total travel, nominally $-175^\circ$ to $+175^\circ$ from calibrated home; mechanical hard stops required |
| **Gripper** | Two-finger parallel gripper; gripping force and opening range TBD |

* **Speed, acceleration, and duty cycle:** The $60^\circ/\text{s}$ speed limit comes from existing project assumptions. Acceleration and duty cycle are preliminary targets to check against motor torque-speed curves, driver limits, and motor thermal ratings.
* **Reach and payload:** Use 2 kg at 500 mm reach (J1 axis to TCP) as the preliminary arm-level design case. This is a target to validate, not an established capability.
* **Positioning accuracy:** Must account for encoder accuracy, belt backlash, and structural compliance—not encoder resolution alone. The $\pm 1^\circ$ requirement applies to the six positioning joints, not the gripper opening/closing mechanism.
* **J1 homing and travel protection:** Use a stationary A3144 Hall sensor and rotating reference magnet as the homing reference, and an absolute single-turn MT6701 for output-angle measurement. Startup homing verifies the mechanical reference and establishes calibrated zero. If the encoder reading is invalid, keep motion disabled and require controlled hand repositioning with the motor unpowered. Independent tab-and-post mechanical hard stops constrain travel, and software limits must remain inboard of the stops.
* **Gripper performance:** Establish the required gripping force, finger travel, and payload retention method during gripper design. The NEMA 11 gripper motor must be evaluated against those requirements separately from the six arm-joint motors.

#### 3.2 Expected Operating Configurations

* Fully extended arm carrying the 2 kg payload.
* Horizontal arm, representing a significant gravitational loading case for J2 and J3.
* Folded arm, for packaging and joint-interference checks.
* Vertical arm, for clearance and load-distribution checks.
* Accelerating and decelerating while carrying the rated payload.
* J1 rotating with the arm extended, for rotational-inertia and base-stability checks.
* Wrist articulation and roll through the intended operating range.
* Gripper opening and closing while holding or releasing the rated payload.

---

### Step 4. Establish the Structural and Mechanical Design Approach

#### 4.1 Materials and Hardware

The robot will use primarily 3D-printed structural components paired with metal fasteners, bearings, shafts, and load-transfer hardware.

**PET-CF** is the preliminary primary structural material, alongside **PLA**, **PLA-CF**, **PETG**, **PC**, and **TPU** selected according to component loading, stiffness, thermal requirements, and print orientation.

#### 4.2 Structural Optimization

Topology optimization may be used to reduce mass in links and brackets. However, printed polymers are anisotropic. Validate stress, deformation, layer adhesion, print orientation, and fastening interfaces rather than relying on topology-optimization results alone.

#### 4.3 Preliminary J1 Mechanical Architecture

A preliminary J1 concept uses a rotating platform with a printed central locating boss, a central 6807-2RS radial-locator candidate, and eight 608-2RS peripheral rollers (four lower supports and four upper retainers) around a captured circular track. The stationary 17HS19-2004S NEMA 17 candidate drives the platform through 20T/120T (6:1) pulleys. The current baseline does not use a metal output shaft. The bearing load path is not validated.

The selected belt is HTD 3M, 9 mm wide: Gates 405-3M-09, 405 mm, 135 teeth. The geometric pitch length is approximately 403.47 mm at C = 83 mm for a two-pulley layout only; 83.92 mm is not automatically valid after an idler is added. A housing-pocket idler plus a slotted motor mount provide fine and coarse belt adjustment, but idler geometry and the final three-pulley path are open. Bearing reactions, support and base stability, belt capacity, motor torque at 60 RPM, and printed-part stress/deflection remain unverified. J1 homing uses a stationary Hall sensor and rotating reference magnet separate from the MT6701 absolute single-turn output encoder. No GPIO assignment or validated electrical interface is established.

---

### Phase 1 Outcome

The preliminary design baseline is a six-positioning-DOF articulated robot with approximately 500 mm reach, a 2 kg payload target, and a separate two-finger gripper actuator. The motor allocation consists of three NEMA 17 motors, two NEMA 23 motors, and two NEMA 11 motors, with the gripper NEMA 11 treated as a separate actuator rather than a positioning joint.

The preliminary unloaded mass estimate is 9.56 kg, with an estimated loaded mass of 11.56 kg. These values remain provisional until the motor inventory is confirmed and the mechanical assemblies are modeled in Autodesk Inventor.

The initial operating envelope includes $60^\circ/\text{s}$ maximum joint speed, $60^\circ/\text{s}^2$ desired angular acceleration, 25% intermittent duty cycle, $\pm 1^\circ$ positioning accuracy, and a 5 mm maximum TCP deflection under rated static payload.

This establishes the starting requirements for Phase 2 load calculations and subsequent J1 mechanical design. Acceleration and deceleration, wrist-axis orientation, gripper force, motor torque-speed performance, and upstream effects of wrist mass must be included before finalizing motor reductions and mechanical components.