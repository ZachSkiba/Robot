## Phase 1 - Establish the Complete Robot's Design Requirements

**Objective:** Establish the overall robot configuration, operating requirements, and preliminary mass budget before detailed J1 CAD design.

---

### Step 1. Define the Robot Configuration

The arm uses a six-degree-of-freedom articulated layout with a freestanding base and a two-finger parallel gripper.

| Joint | Function | Axis Orientation |
| :--- | :--- | :--- |
| **J1** | Base rotation | Vertical |
| **J2** | Shoulder | Horizontal |
| **J3** | Elbow | Parallel to J2 |
| **J4** | Wrist articulation | TBD in CAD |
| **J5** | Wrist rotation | TBD in CAD |
| **J6** | Tool / end-effector rotation | Along tool axis |

| Parameter | Preliminary Target |
| :--- | :--- |
| **Joints** | 6-DOF articulated |
| **Reach** | ~500 mm (J1 axis to tool center point, fully extended) |
| **Payload** | 2 kg |
| **J1 motor** | NEMA 23 |
| **J1 reduction** | Undetermined |
| **Transmission** | Belt-driven |
| **Construction** | Primarily 3D-printed components with metal hardware |
| **Base** | Freestanding (table or floor) |
| **End effector** | Two-finger parallel gripper |

#### Preliminary Link Dimensions

| Section | Preliminary Length |
| :--- | :--- |
| **Base-to-shoulder offset** | 50 mm |
| **Upper arm (J2–J3)** | 200 mm |
| **Forearm (J3–wrist)** | 175 mm |
| **Wrist and tool allowance** | 75 mm |
| **Total nominal reach** | 500 mm |

Dimensions are initial packaging targets and will be refined as joint geometry and assemblies take shape in CAD.

#### Preliminary Motor Arrangement

| Joint | Motor | Mass |
| :--- | :--- | :--- |
| **J1** | NEMA 23 | 1.68 kg |
| **J2** | NEMA 23 | 1.68 kg |
| **J3** | NEMA 17 | 0.390 kg |
| **J4** | NEMA 17 | 0.390 kg |
| **J5** | NEMA 11 | 0.115 kg |
| **J6** | NEMA 11 | 0.115 kg |
| **Total** | | **4.37 kg** |

*Motor masses exclude brackets and transmission hardware.* Locate motors closer to the base or shoulder where practical to cut distal inertia, using remote belt drives only when they offer a clear mechanical advantage without excessive belt length or compliance.

---

### Step 2. Establish the Arm's Mass Estimates

Initial allowances are design targets to validate and update in Autodesk Inventor using assigned material properties, not final predictions.

| Component | Estimated Mass | Basis |
| :--- | :--- | :--- |
| **J1 motor (NEMA 23)** | 1.68 kg | Datasheet |
| **J2 motor (NEMA 23)** | 1.68 kg | Datasheet |
| **J3 motor (NEMA 17)** | 0.390 kg | Datasheet |
| **J4 motor (NEMA 17)** | 0.390 kg | Datasheet |
| **J5 motor (NEMA 11)** | 0.115 kg | Datasheet |
| **J6 motor (NEMA 11)** | 0.115 kg | Datasheet |
| **Upper arm structure** | 0.50 kg | Allowance / Inventor CAD |
| **Forearm structure** | 0.40 kg | Allowance / Inventor CAD |
| **J1 mechanical assembly** | 0.60 kg | Allowance / CAD |
| **J2 mechanical assembly** | 0.40 kg | Allowance / CAD |
| **J3 mechanical assembly** | 0.30 kg | Allowance / CAD |
| **J4 mechanical assembly** | 0.20 kg | Allowance / CAD |
| **J5 mechanical assembly** | 0.15 kg | Allowance / CAD |
| **J6 mechanical assembly** | 0.15 kg | Allowance / CAD |
| **Two-finger gripper** | 0.35 kg | Provisional estimate / CAD |
| **Wiring and cables** | 0.25 kg | Allowance |
| **Wood base plate** | 1.50 kg | Provisional estimate |
| **Estimated robot mass** | **9.17 kg** | Target ~9 kg unloaded |
| **Payload** | 2.00 kg | Design target |
| **Estimated loaded mass** | **11.17 kg** | Combined target |

* **J1 axis vs. payload:** J1 rotates vertically, so payload weight does not act as a direct joint torque the way it does at J2, but mass distribution still governs J1 rotational inertia, bearing loads, and base overturning moment.
* **Freestanding stability:** Size the base footprint and mass from the combined center of mass in the worst-case reach configuration to prevent tipping.

---

### Step 3. Establish Operating Requirements

Define preliminary operating conditions so motors, transmissions, bearings, and structural components can be sized for both static and dynamic loads. Unverified values remain provisional and can be revised as the design develops.

| Parameter | Preliminary Requirement |
| :--- | :--- |
| **Maximum joint speed** | 60°/s maximum |
| **Desired angular acceleration** | 60°/s² |
| **Expected duty cycle** | 25% intermittent operation |
| **Positioning accuracy** | ±1° at each joint output |
| **Maximum allowable deflection** | 5 mm at tool center point under rated static payload |
| **Payload** | 2 kg |
| **Maximum reach** | 500 mm |
| **J1 rotation** | Up to 540° of travel, subject to cable-management constraints |

* **Speed, acceleration, and duty cycle:** The 60°/s speed limit comes from existing project assumptions; acceleration and duty cycle are preliminary targets to check against motor torque-speed curves, driver limits, and motor thermal ratings.
* **Reach vs. payload note:** Existing documentation notes 2 kg within a 400 mm radius, while the Phase 1 target is 2 kg at 500 mm reach. Use 2 kg at 500 mm for preliminary design as the more demanding case unless the 400 mm limit is intentionally retained.
* **Positioning accuracy:** Must account for encoder accuracy, belt backlash, and structural compliance-not encoder resolution alone.

#### Expected Operating Configurations
* Fully extended arm carrying the 2 kg payload
* Horizontal arm (significant gravitational loading case for J2 and J3)
* Folded arm (packaging and joint interference check)
* Vertical arm (clearance and load distribution check)
* Accelerating and decelerating while carrying the rated payload
* J1 rotating with the arm extended (rotational inertia and base stability check)

---

### Step 4. Establish the Structural and Mechanical Design Approach

* **Materials & hardware:** Primarily 3D-printed parts paired with metal fasteners, bearings, and load-transfer hardware. **PET-CF** is the preliminary primary structural material, alongside **PLA**, **PLA-CF**, **PETG**, **PC**, and **TPU** selected per component load, stiffness, thermal, and print-orientation needs.
* **Optimization & anisotropy:** Topology optimization can trim mass on links and brackets, but printed polymers are anisotropic-validate stress and layer-adhesion limits rather than relying on raw optimization output.
* **J1 architecture candidate:** A shaftless, bearing-supported rotating platform is a candidate starting approach to support the rotating structure without a long metal output shaft, letting the motor shaft drive the pulley/belt. Final bearing spacing, pulley geometry, and reduction ratio remain TBD until mechanical load calculations are complete.

**Phase 1 Outcome:** Baseline 6-DOF configuration (~500 mm reach, 2 kg payload, ~9 kg unloaded target, freestanding base) plus preliminary speed, acceleration, duty-cycle, accuracy, and deflection targets established as the starting envelope for J1 and subsequent CAD refinement in Inventor. Include acceleration and deceleration in torque calculations rather than sizing around static loads alone.