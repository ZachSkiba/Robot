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
| **Rotation** | 350° total, nominally −175° to +175° from calibrated home | Mechanical hard stops required; stop design and cable routing require validation |
| **Maximum joint speed** | $60^\circ/\text{s}$ | Preliminary system requirement |
| **Angular acceleration** | $60^\circ/\text{s}^2$ | Preliminary system requirement |
| **Expected duty cycle** | 25% intermittent | Preliminary target; thermal validation required |
| **Positioning accuracy** | $\pm 1^\circ$ at each positioning-joint output | Preliminary target; not guaranteed by encoder resolution alone |
| **Maximum TCP deflection** | 5 mm under rated static payload | Preliminary requirement |
| **J1 gear reduction** | 6:1 | Preliminary candidate; dynamic torque and belt design are unverified |
| **Main actuator** | STEPPERONLINE 17HS19-2004S NEMA 17 candidate | Approx. 390 g; 0.59 N·m holding torque, not running torque |
| **Motor controller** | Teensy 4.1 is the repository's planned motion controller | J1 GPIO/motor/encoder integration is not implemented; no pin is assigned |
| **Position feedback** | MT6701 output encoder and separate Hall home reference | Hardware interface and homing sequence require bench validation |
| **Construction** | Predominantly 3D printed | Design requirement |
| **Main structure** | Printed components with metal fasteners and bearing support | Proposed |
| **J1 envelope** | 300 mm maximum diameter, 120 mm maximum height, 70 mm arm flange target | Preliminary packaging targets |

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
The repository's planned motion controller is the Teensy 4.1. No J1-specific Teensy GPIO mapping or integrated motor/encoder firmware exists yet. The candidate Hall module's output stage and pull-up are unverified; verify its actual circuit and provide a 3.3 V-safe interface before connecting it to any 3.3 V MCU input. Do not infer a pin assignment from this document.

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

Use the interface verified for the exact MT6701 breakout board; do not assume its interface, pinout, supply, or output mode from the sensor name alone. Confirm the selected mode's resolution and accuracy from the applicable datasheet. Nominal resolution is not the same as absolute accuracy.

> **Important Distinction:** The MT6701 measures single-turn output angle; a separate Hall sensor and rotating reference magnet establish home. J1 must rehome after power loss. The 350° mechanical travel envelope is less than one revolution, so a valid home offset and continuous encoder tracking identify position within that envelope. The Hall reference is not a travel limit, hard stop, cable-winding safeguard, or E-stop.

The Hall home magnet is separate from the MT6701 encoder magnet. Keep the two magnetic sensing arrangements from interfering and verify both on the bench.

---

## 4. Belt Drive and Gear Reduction

The belt-driven architecture is preliminary. The current J1 layout uses candidate 20T and 120T HTD 3M pulleys (6:1), 9 mm belt width, and approximately 83 mm center distance. The calculated geometric pitch length is approximately 403 mm; the requested 405 mm, 135-tooth HTD 3M belt is a close Buy-Later candidate. The supplied product URL identifies a 420 mm, 140-tooth variant, so verify the selected variation before ordering. See [J1 transmission requirements](../requirements/transmission-requirements.md) for the calculation and required verification. Verify belt capacity, effective tooth engagement, pretension, and package fit before release.

For J1, use a toothed synchronous belt drive in keeping with the preliminary system requirement. Do not finalize the belt profile or dimensions before checking the load and motor data.

### Belt Design Inputs

| Parameter | Recommendation |
| :--- | :--- |
| **Belt profile** | HTD 3M candidate; capacity unverified |
| **Belt width** | 9 mm candidate; capacity unverified |
| **Reduction** | 20T:120T = 6:1 preliminary candidate |
| **Pulley center distance** | Approximately 83 mm preliminary |
| **Calculated belt pitch length** | Approximately 403 mm geometric estimate; requested 405 mm belt candidate, with catalog variant and center distance to verify |
| **Pulley material** | 3D-printed candidate; tooth, hub, and fatigue strength unverified |
| **Tensioning** | Adjustable motor mount proposed; final range and pretension TBD |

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

> **Important Design Limitation:** The pitch, width, and tooth counts above are preliminary J1 geometry, not validated component ratings. Confirm transmitted torque, belt tension, tooth engagement, and manufacturer load ratings before release.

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
4. A bearing-supported rotating platform with a printed locating boss; no metal output shaft is in the current design baseline.
5. A large timing pulley connected to the rotating output structure.
6. A smaller pulley driven by the NEMA 17 motor.

The base material, footprint, and attachment pattern remain open. Any prototype mounting plate must be checked for bending, local fastener loads, and freestanding stability; the 300 mm envelope alone does not establish stability.

### Motor Orientation
The preliminary arrangement mounts the motor vertically with its shaft pointing downward, with the motor center approximately 83 mm from the J1 axis.

The main concern is ensuring that the motor mount does not interfere with the output shaft, bearing arrangement, belt path, or rotating structure.

The motor should be supported through a rigid mounting interface rather than relying on the belt to support its weight.

---

## 7. Rotation Range and Homing

The J1 design target is **350° total travel**, nominally from −175° to +175° relative to the calibrated Hall home position. Positive mechanical hard stops on the stationary base and rotating platform shall enforce this envelope independently of software. Set normal software limits inboard of the hard stops by a validated stopping-distance and tolerance margin; do not use stop contact as routine motion control.

Use the MT6701 as the single-turn output-position encoder and a separate stationary Hall sensor with rotating reference magnet for homing. After power loss, start unhomed and perform a bounded two-pass homing sequence: search toward the Hall reference, stop on a debounced detection, back away until the sensor releases and clearance is reached, then approach slowly and capture the MT6701 angle after a confirmed stop. Re-approach speed, filtering, and homing travel limits require bench validation.

Because 350° is less than 360°, no two positions in the permitted range differ by one complete encoder revolution. The controller must nevertheless unwrap the MT6701's 0°/360° transition between consecutive samples, reject implausible jumps, and invalidate tracking if continuity is lost. No separate multi-turn absolute sensor is required for this bounded range, but the Hall sensor does not protect against a failed stop or unsafe cable routing.

Route and validate cables over the full mechanical range. Mechanical stops, software limits, Hall homing, E-stop, and watchdog protection are separate functions.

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

The current simplified mechanical model estimates J1 inertia as $0.88157\text{ kg}\cdot\text{m}^2$, giving $0.9232\text{ N}\cdot\text{m}$ inertial torque at $1.0472\text{ rad/s}^2$. Applying the document's preliminary 10% friction allowance and 1.5 design factor gives a $1.52\text{ N}\cdot\text{m}$ output-side screen. At 6:1 and assumed 90% transmission efficiency, the motor screen is approximately $0.281\text{ N}\cdot\text{m}$. These results are calculation checks on the stated model, not validated loads: the model omits the J1 motor rotor, rotating platform, transmission hardware, and other unmodeled mass.

At 6:1, the motor runs at 60 RPM for the $10$ RPM output maximum. The available NEMA 17 torque-speed curve begins at 90 RPM, so it does not verify torque at the required speed. The 6:1 ratio and selected motor are not confirmed feasible.

The same model estimates a $20.92\text{ N}\cdot\text{m}$ static overturning moment at J1 in the fully extended horizontal configuration. For a simplified 300 mm circular support footprint with centered stationary mass, the static tipping threshold is $20.92/(9.81 \times 0.15) \approx 14.2\text{ kg}$ of stationary mass; applying a provisional 1.5 factor gives approximately 21.3 kg. These are screening calculations, not approved ballast requirements: base geometry, actual support polygon, combined center of mass, mounting, and the final arm pose must be modeled before sizing the base.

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
| **Planned motion controller** | Teensy 4.1 |
| **J1 firmware integration** | Not implemented; GPIO and encoder interfaces are unassigned |
| **J1 encoder** | MT6701 |
| **Encoder mounting** | Directly measuring J1 output shaft |
| **Hall home reference** | Stationary Hall module and separate rotating magnet; polarity and electrical interface TBD |
| **Belt** | HTD 3M, 405 mm × 9 mm, 135-tooth Buy-Later candidate; supplied URL identifies 420 mm/140 teeth |
| **Pulley arrangement** | 20T/120T, 6:1; approximately 83 mm center distance; geometric pitch length approximately 403 mm |
| **Pulley material** | 3D-printed candidate; strength and wear unverified |
| **Structural material** | PC / PET-CF |
| **Motor orientation** | Vertical; shaft pointing down |
| **Base** | Freestanding; footprint, material, and mounting interface TBD |
| **Bearing support** | Central 6807 locator candidate + 8 peripheral 608-2RS rollers (4 lower, 4 upper) + captured track; load path unvalidated |
| **Rotation target** | 350° total, nominally −175° to +175° |
| **Overall reach** | Approximately 500 mm |
| **Payload target** | 2 kg |
| **Manufacturing** | Predominantly 3D printed |

> **Encoder / Electrical Check:** The MT6701's actual breakout-board interface, supply, and pinout must be verified. The HiLetgo Hall module listing says 5 V but does not establish its output circuit or polarity. Verify the circuit and use a 3.3 V-safe input interface before connecting to the Teensy; no GPIO pin is assigned.

---

## 11. Remaining Engineering Decisions

These are the items that should be resolved during CAD development rather than arbitrarily fixed now:

1. **Support load path:** Calculate bearing reactions and validate radial, axial, and overturning support; assess track, preload, and wear.
2. **Printed support geometry:** Validate locating boss/platform deflection, printed axle bending, bearing seats, and retention; current design excludes a metal shaft.
3. **Belt system:** Select a catalog belt with the adjustable center distance; verify tension, wrap, capacity, and tooth loading.
4. **Motor feasibility:** Obtain torque-speed data applicable at 60 RPM and the actual driver/supply conditions.
5. **Hall/encoder interface:** Confirm magnets, air gaps, sensor electrical behavior/polarity, and 3.3 V-safe wiring.
6. **Homing and travel protection:** Finalize the two-pass Hall homing profile, calibrate the reference, and design/validate hard stops and inboard software limits.
7. **Base and mounting:** Finalize freestanding footprint, material, interface, and stability.
8. **Cable management:** Physically validate the full 350-degree path and clearances at both hard stops.
9. **Structural validation:** Evaluate printed-part stress, deflection, creep, wear, and manufacturing orientation.
10. **Payload validation:** Reconcile the complete arm's CAD mass distribution and joint loads.

---

## 12. Recommended CAD Development Sequence

1. **Base mounting plate:** Establish the overall footprint and mounting interface.
2. **Bearing-supported J1 housing:** Model the central locator, peripheral rollers, captured track, and rotating platform as a preliminary load path.
3. **NEMA 17 motor mounting:** Establish its orientation and service access in the J1 layout.
4. **Belt and pulley assembly:** Model 20T/120T 6:1 and the approximately 403 mm geometric pitch length; check the 405 mm belt candidate, confirm its catalog variation, and adjust center distance after capacity checks.
5. **Encoder and home-reference assemblies:** Keep the MT6701 position magnet and Hall home magnet/sensor distinct; provide adjustment and electrical access.
6. **Rotating upper structure:** Design the interface that connects J1 to the rest of the arm.
7. **CAD validation:** Check clearances, interference, assembly access, rotation limits, and mounting.