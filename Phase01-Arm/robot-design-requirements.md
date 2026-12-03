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
| **J1 motor** | NEMA 17 |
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

#### Preliminary Motor Allocation and Placement

These are preliminary selections, not validated final motor sizes.

| Joint | Function | Preliminary Motor | Candidate Driver | Preliminary Placement |
| :--- | :--- | :--- | :--- | :--- |
| **J1** | Base rotation | NEMA 17 | TMC2209; compatibility unverified | Fixed to the stationary base; drives the rotating J1 assembly by belt |
| **J2** | Shoulder | NEMA 23 | DM556T; compatibility unverified | At the shoulder assembly |
| **J3** | Elbow | NEMA 23 | DM556T; compatibility unverified | Carried by the moving arm, near the bottom of the J2 shoulder assembly; drives J3 remotely by belt |
| **J4** | Wrist articulation | NEMA 17 | TMC2209; compatibility unverified | At or near J4, pending packaging |
| **J5** | Wrist rotation | NEMA 11 | TMC2209; compatibility unverified | At or near J5, pending packaging |
| **J6** | Tool rotation | NEMA 11 | TMC2209; compatibility unverified | At or near J6, pending packaging |

Mount the J3 motor as close to the J2 axis as practical, but do not model its center of mass on the axis. Until CAD locates it, use a preliminary center of mass 75 mm from the J2 axis along the upper-arm direction. The motor is supported by the moving arm, not by the stationary floor or table base. Confirm belt routing, tensioning access, clearance, and serviceability in CAD.

#### Candidate Motor and Driver Information

These are procurement-list claims and proposed pairings, not verified datasheet values or confirmation that the listed parts are on hand.

| Motor allocation | Candidate model and listing data | Candidate driver | Remaining checks |
| :--- | :--- | :--- | :--- |
| J1/J4 NEMA 17 | STEPPERONLINE 17HS19-2004S; 0.59 N·m holding torque, 2.0 A/phase, 390 g | TMC2209 | Confirm these are the actual units; verify driver current, supply, and 24 V torque-speed conditions |
| J2/J3 NEMA 23 | STEPPERONLINE 23HS45-4204S; 3.0 N·m holding torque, 4.2 A/phase, approximately 1.68 kg | DM556T | Confirm motor revision and driver/supply compatibility; available curve is specified at 36 V |
| J5/J6 NEMA 11 | YEJMKJ, ASIN B0FHHSVXQ7; 0.080 N·m holding torque, 0.8 A/phase, 115 g; rotor inertia 8.5 × 10⁻⁷ kg·m² | TMC2209 | Confirm these are the actual units and verify driver current; no torque-speed curve is available |

The supplied NEMA 17 curve is reported at 24 V and 2 A/phase; the NEMA 23 curve is reported at 36 V and 4.2 A/phase. The listed system supply is 24 V, so the NEMA 23 curve does not establish performance with that supply. NEMA 23 reference data differ on winding resistance/inductance (0.9 Ω/3.8 mH versus 0.88 Ω/3.4 mH), and rotor inertia is not consistently listed; verify the exact revision before using those values. The procurement plan lists six TMC2209 drivers and two DM556T drivers, but does not establish that the components are owned or electrically compatible with the motors.

Other supplied listing values relevant to electrical sizing are 1.4 Ω and 3.0 mH ±20% for the NEMA 17, and 6.1 Ω and 4.2 mH ±20% for the NEMA 11. Verify these against the actual units and driver documentation before setting current or selecting the supply.

#### Preliminary Motor Mass Budget

The motor masses are candidate listing values; the robot total remains preliminary because other component masses are allowances and the actual installed motors are unconfirmed. Motor brackets and transmission hardware are excluded.

| Joint | Motor | Budget Mass | Basis / Status |
| :--- | :--- | :--- | :--- |
| **J1** | NEMA 17 | 0.390 kg | Candidate 17HS19-2004S listing mass; confirm actual unit |
| **J2** | NEMA 23 | 1.68 kg | Approximate candidate 23HS45-4204S listing mass; confirm actual unit/revision |
| **J3** | NEMA 23 | 1.68 kg | Approximate candidate 23HS45-4204S listing mass; confirm actual unit/revision |
| **J4** | NEMA 17 | 0.390 kg | Candidate 17HS19-2004S listing mass; confirm actual unit |
| **J5** | NEMA 11 | 0.115 kg | Candidate YEJMKJ listing mass; confirm actual unit |
| **J6** | NEMA 11 | 0.115 kg | Candidate YEJMKJ listing mass; confirm actual unit |
| **Motor subtotal** | | **4.37 kg** | Preliminary budget, not a verified inventory total |

The procurement list identifies two NEMA 23s, three NEMA 17s, and two NEMA 11s, but lists the NEMA 23 and NEMA 11 purchases under “Buy Later” and does not confirm that the units are on hand. This allocation uses two NEMA 17s, two NEMA 23s, and two NEMA 11s, leaving one NEMA 17 as a spare/test motor if the listed quantities are acquired.

---

### Step 2. Establish the Arm's Mass Estimates

Initial allowances are design targets to validate and update in Autodesk Inventor using assigned material properties, not final predictions.

| Component | Estimated Mass | Basis |
| :--- | :--- | :--- |
| **J1 motor (NEMA 17)** | 0.390 kg | Candidate 17HS19-2004S listing mass; confirm actual unit |
| **J2 motor (NEMA 23)** | 1.68 kg | Approximate candidate 23HS45-4204S listing mass; confirm actual unit/revision |
| **J3 motor (NEMA 23)** | 1.68 kg | Approximate candidate 23HS45-4204S listing mass; confirm actual unit/revision |
| **J4 motor (NEMA 17)** | 0.390 kg | Candidate 17HS19-2004S listing mass; confirm actual unit |
| **J5 motor (NEMA 11)** | 0.115 kg | Candidate YEJMKJ listing mass; confirm actual unit |
| **J6 motor (NEMA 11)** | 0.115 kg | Candidate YEJMKJ listing mass; confirm actual unit |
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
| **Estimated robot mass** | **9.17 kg** | Preliminary estimate using candidate listing masses and non-motor allowances |
| **Payload** | 2.00 kg | Design target |
| **Estimated loaded mass** | **11.17 kg** | Preliminary estimate using candidate listing masses and non-motor allowances |

The non-motor allowances in this table total 4.80 kg. The unloaded estimate is therefore $4.80 + 4.37 = 9.17$ kg, and the rated-payload estimate is 11.17 kg. The supplied candidate listing masses match the previous mass placeholders, so the estimated totals do not change. Actual motor inventory, exact revisions, measured component masses, and CAD assembly mass properties still require confirmation.

* **J1 axis vs. payload:** J1 rotates vertically, so payload weight does not act as a direct joint torque the way it does at J2, but mass distribution still governs J1 rotational inertia, bearing loads, and base overturning moment. The J1 motor housing is fixed to the base and is not part of the rotating-arm inertia.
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
* **Reach and payload:** Use 2 kg at 500 mm reach (J1 axis to tool center point) as the preliminary arm-level design case. This is a target to validate, not an established capability.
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