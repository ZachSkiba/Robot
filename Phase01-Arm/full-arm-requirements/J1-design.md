# J1 Mechanical Design Summary - Updated Design Direction

* **Course:** MMAE 497 – Special Topics
* **Professor:** Ersin Das
* **Project:** Mechanical design and CAD development of J1 for a 6-DOF robotic arm
* **Primary Objective:** Develop a mechanically sound, predominantly 3D-printed J1 assembly that can serve as the foundation for the remaining robotic arm.

---

## 1. Overall Design Objectives

The J1 assembly will be designed around the following targets:

| Parameter | Design Target | Status |
| :--- | :--- | :--- |
| **Payload capacity** | 2 kg | Target; requires validation |
| **Arm reach** | Approximately 500 mm | Preliminary requirement; requires validation |
| **Rotation** | Up to 540° | Preferred, subject to cable routing |
| **Maximum joint speed** | $60^\circ/\text{s}$ | Preliminary system requirement |
| **Angular acceleration** | $60^\circ/\text{s}^2$ | Preliminary system requirement |
| **Expected duty cycle** | 25% intermittent | Preliminary target; thermal validation required |
| **Positioning accuracy** | $\pm 1^\circ$ at each positioning-joint output | Preliminary target; not guaranteed by encoder resolution alone |
| **Maximum TCP deflection** | 5 mm under rated static payload | Preliminary requirement |
| **J1 gear reduction** | 6:1 | Preliminary candidate; dynamic torque and belt design are unverified |
| **Main actuator** | NEMA 17 | 17HS19-2004S is the procurement candidate; actual unit and operating torque remain unverified |
| **Motor controller** | ESP32 initially, Teensy migration later | Development strategy |
| **Position feedback** | Magnetic absolute encoder | Selected from available inventory |
| **Construction** | Predominantly 3D printed | Design requirement |
| **Main structure** | Printed components with metal fasteners and bearing support | Proposed |

The 2 kg payload and 500 mm reach are design goals, not established capabilities. The final design must be evaluated against motor torque, joint loading, bearing capacity, belt tension, structural stiffness, and printed-part strength.

The design should prioritize mechanical reliability, reasonable manufacturing complexity, and the ability to expand into the remaining five joints.

---

## 2. Motor and Electronics Architecture

### J1 Motor
* **Frame size:** NEMA 17, per the preliminary joint allocation
* **Procurement-list candidate:** STEPPERONLINE 17HS19-2004S; 2.0 A/phase, 390 g, and 59 N·cm (about 0.59 N·m) holding torque
* **Rotor inertia:** Unverified
* **Torque-speed data:** Candidate curve reported at 24 V, 2 A/phase, half-step; verify against the exact motor and driver configuration
* **Driver candidate:** TMC2209 from the procurement plan; phase-current and supply compatibility are unverified

The previously documented NEMA 23 model and its 3 N·m holding-torque figure are not the J1 allocation. Do not use them to size J1. The preliminary J1 output torque target is in the mechanical-requirements document; verify the selected motor's available torque at operating speed.

### Controller Strategy
The initial development will use the ESP32 because it is less expensive and easier to experiment with.

**Planned development sequence:**
1. ESP32-based initial motor control and encoder integration.
2. Validate the mechanical assembly, homing sequence, and basic motion.
3. Migrate to the Teensy 4.1 for the final controller architecture.
4. Validate the final system with the intended motor drivers and safety hardware.

The Teensy is the preferred final controller because of its real-time processing capabilities. The ESP32 is a development choice, not a permanent limitation on the mechanical design.

> **Safety Note:** The motor should remain independently disableable through the E-stop and driver-enable/power architecture. A controller migration alone does not provide functional safety.

---

## 3. Encoder Selection

Two encoder models are available:
* AS5600
* MT6701

The J1 design should use the **MT6701** as the preferred encoder.

| Characteristic | AS5600 | MT6701 |
| :--- | :--- | :--- |
| **Resolution** | 12-bit | 14-bit |
| **Nominal counts/revolution** | 4,096 | 16,384 |
| **Measurement type** | Magnetic absolute | Magnetic absolute |
| **Position feedback** | Yes | Yes |
| **Preferred J1 choice** | Secondary | Primary |

The MT6701 offers four times the nominal angular resolution.

The encoder should measure the actual J1 output angle, ideally at the joint shaft rather than only measuring the motor shaft. This captures transmission motion and makes it possible to detect errors caused by belt compliance, skipped steps, or mechanical movement.

The magnet must be aligned concentrically with the encoder and maintain the manufacturer's specified air gap.

> **Important:** Higher encoder resolution does not automatically guarantee equivalent absolute accuracy. Magnet alignment, sensor mounting, calibration, and electrical noise remain important.

### Output-Shaft Encoder Mounting

Mounting the encoder directly on the J1 output shaft is the better choice when the goal is to measure actual joint position. With a belt reduction, a motor-side sensor only tracks the motor's rotation and cannot directly catch errors from belt slip, belt stretch, pulley movement, or structural compliance. Measuring at the output shaft captures the joint angle after those transmission elements.

**Recommended arrangement:**
* Attach the encoder magnet concentrically to the J1 output shaft so it rotates with the shaft.
* Mount the sensor PCB to the stationary bearing housing or base plate so it cannot rotate with the shaft.
* Maintain concentricity and keep the magnet-to-sensor air gap within the manufacturer's specification.

Use the **MT6701** as the preliminary choice if your breakout board exposes its I²C or SSI interface, which provides the 14-bit absolute angle output. Keep in mind that 14-bit resolution is not the same as 14-bit absolute accuracy-check the datasheet for angular nonlinearity and error limits.

> **Important Distinction:** Output-shaft feedback does not replace a homing routine or travel limits. Pair the encoder with a dedicated home/limit switch or reference method, and include mechanical travel stops where appropriate.

---

## 4. Belt Drive and Gear Reduction

The belt-driven architecture is preliminary. The full-arm transmission calculation identifies 6:1 as a J1 reduction candidate, but it is not a validated selection. Belt hardware and pulley dimensions remain unselected pending torque-speed, load, and packaging checks.

For J1, use a toothed synchronous belt drive in keeping with the preliminary system requirement. Do not finalize the belt profile or dimensions before checking the load and motor data.

### Belt Design Inputs

| Parameter | Recommendation |
| :--- | :--- |
| **Belt profile, pitch, and width** | TBD from transmitted torque, speed, tooth engagement, and manufacturer ratings |
| **Belt and pulley materials** | TBD after load, wear, and manufacturability review |
| **Reduction** | 6:1 preliminary candidate; verify against output torque and speed |
| **Pulley tooth counts** | TBD after belt capacity and packaging checks |
| **Tensioning** | Provide an adjustable mount or tensioning feature if supported by final packaging |

### Why a Belt Drive?
* Allows the motor to be positioned away from the joint.
* Reduces the mass carried by moving arm sections.
* Provides mechanical speed reduction.
* Allows relatively large reduction ratios without complicated gearing.
* Makes the assembly easier to manufacture and modify.

### Pulley Design
Both pulleys can be 3D printed, but the motor pulley and output pulley need different considerations:
* **Motor pulley:** Smaller diameter, accurate tooth geometry, secure shaft attachment.
* **Output pulley:** Larger diameter, sufficient tooth engagement, rigid attachment to the output shaft or hub.

The output pulley should not simply be attached to a printed arm section and expected to carry all the joint loads. It needs a mechanically supported hub connected to the bearing-supported output structure.

> **Important Design Decision:** Do not select belt pitch, width, or tooth counts until transmitted torque, belt tension, tooth engagement, and manufacturer load ratings are checked.

### Selecting the Reduction
For a belt reduction:
$$T_{\text{output}} = T_{\text{motor}} \times R \times \eta$$

where $R$ is the reduction ratio and $\eta$ is transmission efficiency. Use the actual motor torque-speed curve at the required motor speed; holding torque alone is not a valid dynamic sizing value. The ratio must satisfy both the output torque and the 60°/s joint-speed target. Keep the pulley arrangement adaptable until those checks and belt ratings are complete.

---

## 5. 3D Printing Material Selection

Available materials:
* PLA
* PLA-CF
* TPU
* PETG
* PC
* PET-CF

I would not use one material for the entire robot. Different components have different mechanical requirements.

### Material Breakdown

* **Polycarbonate (PC)** - *Preferred for loaded structural parts*
  * Good toughness and impact resistance.
  * Suitable for motor mounts, structural brackets, and pulley hubs.
  * Requires careful printing and dimensional control.
* **PET-CF** - *Preferred for stiff structural components*
  * High stiffness and good dimensional stability.
  * Useful for bearing housings, brackets, and rigid structural components.
  * Can be more brittle than PC depending on formulation and print orientation.
* **PLA-CF**
  * Good stiffness and dimensional accuracy.
  * Useful for prototypes and lightly loaded structural components.
  * Not my first choice for heavily loaded or impact-prone parts.
* **PETG**
  * Good for covers, guards, cable guides, and noncritical brackets.
  * Easier to print than PC.
  * Less desirable for highly loaded parts because of creep and deformation.

### Proposed Material Allocation

| Component | Material |
| :--- | :--- |
| **Main J1 structural housing** | PC or PET-CF |
| **Motor mounting bracket** | PC |
| **Bearing housings** | PET-CF |
| **Belt pulleys** | PC initially |
| **Encoder mounts** | PETG or PET-CF |
| **Protective covers** | PETG |
| **Cable guides** | PETG |
| **Flexible cable strain relief** | TPU |
| **Initial prototypes** | PLA / PLA-CF |

I would prioritize PC for the loaded pulley and motor mounting components, and PET-CF for stiff bearing-support structures.

> **Qualification:** Carbon-fiber filament is not automatically stronger in every direction. Print orientation, layer adhesion, wall thickness, infill, and geometry determine the actual part strength. Critical bearing seats and motor interfaces should use metal inserts or appropriate metal hardware.

---

## 6. J1 Mounting and Base Configuration

### Proposed Mounting Arrangement
I like the idea of mounting J1 to a larger base plate. However, I would not rely on simply screwing a printed J1 assembly into a piece of wood.

A better arrangement would be:
1. A thick plywood or aluminum base plate.
2. J1 structural housing mounted to the base plate.
3. Metal fasteners securing the housing.
4. A bearing-supported rotating output shaft.
5. A large timing pulley connected to the rotating output structure.
6. A smaller pulley driven by the NEMA 17 motor.

### Base Mounting Recommendation
For the first prototype, thick plywood is acceptable as a mounting foundation.

However, I recommend:
* Using approximately 18–25 mm plywood as an initial prototype base.
* Through-bolting the assembly rather than relying on wood screws.
* Using washers and a backing plate to distribute loads.
* Keeping the bearing support and motor mount rigidly connected.

For the eventual version, an aluminum mounting plate would provide a more repeatable and dimensionally stable foundation.

### Motor Orientation
Your proposed motor orientation is reasonable.

The NEMA 17 mounting orientation is not established. If mounted vertically, check:
* Motor body above the mounting interface.
* Shaft pointing downward.
* Motor pulley below the motor mounting plane.
* Belt connecting the motor pulley to the larger J1 pulley.

This can produce a compact base footprint while keeping the motor close to the rotational axis.

The main concern is ensuring that the motor mount does not interfere with the output shaft, bearing arrangement, belt path, or rotating structure.

The motor should be supported through a rigid mounting interface rather than relying on the belt to support its weight.

---

## 7. Rotation Range and Homing

The preferred rotation range is up to 540°.

However, this requires an important distinction:

> **Homing establishes the reference position; it does not eliminate cable winding.**

A correct homing sequence can establish the initial position and allow the controller to track movement beyond one revolution. The encoder and control system must also correctly track the multi-turn position.

### Requirements for a 540° Range
* Use an absolute encoder for the joint's instantaneous angular position.
* Use a dedicated homing switch or reference sensor.
* Establish a known home position during startup.
* Track commanded movement beyond 360°.
* Implement software travel limits.
* Provide adequate cable slack and a controlled cable-routing loop.
* Include mechanical travel protection where appropriate.

A 540° range is feasible in principle, but cable management must be designed around it. If unrestricted continuous rotation is eventually required, a slip ring may be necessary.

I would design the mechanical assembly to accommodate 540° if practical, but I would not make that a condition for the first successful prototype.

---

## 8. Motor Placement Throughout the Robot

Your idea of keeping motors as close to the base as possible is correct from a mechanical design standpoint. The goal is to reduce the mass carried by each successive joint.

### Proposed Architecture
* **J1:** NEMA 17 fixed to the stationary base, driving the rotating assembly through a belt.
* **J2:** NEMA 23 at the shoulder assembly.
* **J3:** NEMA 23 carried by the moving upper-arm assembly near the bottom of the J2 shoulder assembly, driving J3 remotely through a belt. The preliminary load model places its center of mass 75 mm from the J2 axis; this is not assumed to be exactly on the axis.
* **J4:** NEMA 17; exact placement depends on torque and wrist packaging.
* **J5:** NEMA 17; placement depends on torque and wrist packaging.
* **J6:** NEMA 11; placement depends on torque and wrist packaging.
* **Gripper:** Separate NEMA 11 actuator, distinct from the six positioning joints.

This approach reduces distal mass and therefore reduces the inertial loading on the shoulder and elbow joints.

However, longer belts introduce additional concerns:
* Belt tension and bearing loads.
* Belt stretch and compliance.
* Pulley alignment.
* Belt routing around moving joints.
* Backlash and positioning accuracy.

I would use remote belt transmission where it produces a meaningful reduction in moving mass, rather than forcing every motor to be remotely mounted.

---

## 9. Payload and Reach Feasibility

The two primary goals are:
* **2 kg** payload.
* **Approximately 500 mm** reach.

These should remain the design targets, but we should not claim that the current motor selection guarantees them.

The overall reach target is 500 mm from the J1 axis, with a preliminary 50 mm base-to-shoulder offset. The modeled payload moment at a horizontal J2 shoulder axis is therefore based on 450 mm:
$$T = mgL$$
$$T = (2)(9.81)(0.45) = 8.83\text{ N}\cdot\text{m}$$

This is the payload contribution only; the mechanical-requirements calculation also includes the modeled link, motor, and gripper masses.

The current mechanical model estimates J1's arm inertia as $0.88157\text{ kg}\cdot\text{m}^2$. At the preliminary angular acceleration of $60^\circ/\text{s}^2$ ($1.0472\text{ rad/s}^2$), this gives $0.9232\text{ N}\cdot\text{m}$ of acceleration torque and a $1.52\text{ N}\cdot\text{m}$ output-side design target after the stated friction allowance and design factor. With a 6:1 reduction and assumed 90% belt efficiency, the motor torque screen is approximately $0.281\text{ N}\cdot\text{m}$.

At 6:1, the motor would run at 30 RPM for a $30^\circ/\text{s}$ output target and 60 RPM at the $60^\circ/\text{s}$ maximum. The available NEMA 17 curve begins at 90 RPM, so it does not verify torque at these J1 operating speeds; the 6:1 ratio remains a candidate, not a confirmed feasible selection. The calculation also excludes the J1 motor rotor, rotating platform, transmission hardware, and other unmodeled mass.

The same full-arm model estimates a $20.92\text{ N}\cdot\text{m}$ static overturning moment at J1 in the fully extended horizontal configuration. Bearing reactions and base stability still require checks using the final support spacing, geometry, and base footprint.

> **Important Distinction:** This payload moment applies to a horizontal shoulder axis, not directly to J1's vertical rotation axis. J1 must instead be evaluated for rotational inertia, acceleration torque, bearing loads, and overturning moments.

The 500 mm reach should therefore be treated as a preferred overall arm dimension, with the shoulder and elbow joints sized around the resulting loads.

### Incremental Design Sequence
1. Complete a mechanically sound J1.
2. Establish the shoulder mounting interface.
3. CAD the remaining arm links and joints.
4. Calculate the actual mass distribution and payload requirements.
5. Revisit motor sizing and transmission ratios.

---

## 10. Current Design Decisions

This is the proposed direction to use when developing the initial CAD assembly.

| Component | Current Decision |
| :--- | :--- |
| **J1 motor** | STEPPERONLINE 17HS19-2004S candidate; 2.0 A/phase, 390 g, and 59 N·cm listed; verify actual unit and dynamic performance |
| **Motor driver** | TMC2209 candidate; compatibility unverified |
| **Initial controller** | ESP32 |
| **Future controller** | Teensy 4.1 |
| **J1 encoder** | MT6701 |
| **Encoder mounting** | Directly measuring J1 output shaft |
| **Belt profile, pitch, and width** | TBD by torque and speed verification |
| **Pulley material** | TBD by load and wear verification |
| **Structural material** | PC / PET-CF |
| **Reduction** | 6:1 preliminary candidate; verify torque at operating speed and finalize after belt/package checks |
| **Motor orientation** | TBD after motor model and packaging are confirmed |
| **Base** | Through-bolted plywood prototype |
| **Bearing support** | Metal bearings in rigid printed housings |
| **Rotation target** | Up to 540° |
| **Overall reach** | Approximately 500 mm |
| **Payload target** | 2 kg |
| **Manufacturing** | Predominantly 3D printed |

> **Encoder Correction:** The MT6701's 14-bit absolute reading is available through I²C or SSI. Its PWM output is 12-bit, and its incremental ABZ mode has a separate programmable resolution. We should use the appropriate digital interface on the actual breakout board rather than assume every output provides 14-bit resolution.

---

## 11. Remaining Engineering Decisions

These are the items that should be resolved during CAD development rather than arbitrarily fixed now:

1. **Bearing arrangement:** Determine the spacing and configuration needed to support radial, axial, and overturning loads.
2. **Output shaft:** Determine shaft diameter, material, bearing interfaces, and pulley attachment.
3. **Pulley dimensions:** Finalize tooth counts and center distance to achieve the desired reduction.
4. **Belt sizing:** Verify belt width, allowable tension, and torque capacity.
5. **Motor mount:** Develop an adjustable, rigid NEMA 17 mounting bracket.
6. **Encoder mounting:** Design a concentric magnet mount and protected sensor housing.
7. **Base attachment:** Finalize the through-bolt pattern and reinforcement.
8. **Cable management:** Verify that 540° rotation is possible without cable interference.
9. **Structural validation:** Evaluate printed-part stresses, deflection, and bearing-seat strength.
10. **Payload validation:** Calculate the complete arm's mass distribution and joint torque requirements.

---

## 12. Recommended CAD Development Sequence

1. **Base mounting plate:** Establish the overall footprint and mounting interface.
2. **Bearing-supported J1 housing:** Establish the fixed structure, bearing positions, and rotating shaft.
3. **NEMA 17 motor mounting:** Establish its orientation and service access in the J1 layout.
4. **Belt and pulley assembly:** Determine the ratio and belt dimensions only after motor torque-speed and belt capacity checks; keep the pulley arrangement adaptable.
5. **Encoder assembly:** Integrate the MT6701 and magnet with the output shaft.
6. **Rotating upper structure:** Design the interface that connects J1 to the rest of the arm.
7. **CAD validation:** Check clearances, interference, assembly access, rotation limits, and mounting.