## Phase 4 — Develop the J1 Mechanical Design

**Objective:** Convert the calculated mechanical requirements into an actual mechanical assembly.

---

### Step 10. Establish the J1 Design Envelope

**Objective:** Establish the preliminary packaging dimensions and component locations for J1 using the complete robot's geometry, mass distribution, and operating requirements.

The envelope defines the space available for the J1 mechanism. It does not mean every component dimension is finalized; bearing sizes and shaft dimensions will be established in the following steps.

#### 10.1 Design Requirements and Boundary Conditions

| Parameter | Current Design Value |
| :--- | :--- |
| **Robot configuration** | 6-DOF articulated arm |
| **Maximum reach from J1** | Approximately 500 mm |
| **Payload** | 2 kg |
| **J1 axis** | Vertical |
| **Preferred J1 travel** | $540^\circ$ |
| **Maximum output speed** | 10 RPM |
| **Output acceleration** | $1.047\text{ rad/s}^2$ |
| **J1 motor** | NEMA 17, $42 \times 42 \times 47\text{ mm}$ |
| **Output feedback** | MT6701 magnetic encoder |
| **Construction** | Predominantly 3D-printed |
| **Base configuration** | Freestanding |

The current fully extended horizontal-arm estimate gives:
* **Moving assembly mass:** 7.62 kg
* **Moving assembly horizontal center of mass:** Approximately 280 mm from J1
* **Static overturning moment:** Approximately $20.92\text{ N}\cdot\text{m}$

These are preliminary estimates based on the Phase 2 mass model. They will be used for packaging and structural design until actual CAD mass properties are available.

#### 10.2 Maximum Base Diameter

* **Preliminary design target:** $\varnothing 300\text{ mm}$

Using 300 mm as the maximum base diameter for the initial J1 design is a packaging target, not yet a validated stability limit. For the current simplified model, a 300 mm base requires approximately 6.6 kg of stationary centered mass just to balance the arm at the static tipping threshold. A preliminary 1.5 stability factor would require approximately 13.75 kg of stationary centered mass.

Those figures assume the stationary mass is centered at J1. The actual requirement must be recalculated using the complete robot's mass distribution and ground-contact geometry.

The base should therefore:
* Keep heavy stationary components close to the J1 axis.
* Place the power supply, drivers, and controller low in the base.
* Allow additional low-mounted ballast if the final stability analysis requires it.
* Provide a rigid mounting interface for the J1 assembly.

A 1/2-inch plywood plate may be used for an initial prototype, but its bending stiffness and local bolt-bearing strength must be checked. It should not be treated as validated structural support yet.

#### 10.3 Output Shaft Location

The J1 output shaft will be located at the geometric center of the base.
* **Shaft axis:** Vertical.
* **Shaft center:** Coincident with the robot's main yaw axis.
* **Output:** Rotating upper arm mounting flange.
* **Support:** Two vertically spaced bearings, subject to bearing selection and load analysis.

This arrangement provides a direct central rotation axis and allows the motor and transmission to be packaged around it.

#### 10.4 Motor Location and Orientation

The NEMA 17 motor will be mounted stationary to the lower J1 housing, offset from the output shaft.

Proposed orientation:
* Motor body above its mounting bracket.
* Motor shaft pointing downward.
* Small drive pulley (20T) attached to the motor shaft.
* Larger driven pulley (120T) attached to the output shaft or its supported hub.

The motor should be mounted on an adjustable bracket to permit belt installation, alignment, and tension adjustment. The motor's nominal radial center distance is set to approximately 83 mm for initial CAD layout (based on the 20T/120T HTD 3M geometry and 300 mm pitch-length belt), subject to bracket adjustment, actual purchasable belt availability, and housing clearance.

#### 10.5 Maximum Assembly Height

* **Preliminary CAD target:** 120 mm above the base mounting plane.

This is a packaging target, not a confirmed maximum imposed by the robot geometry.

| Region | Components |
| :--- | :--- |
| **Lower region** | Motor pulley, output pulley, timing belt |
| **Middle region** | Bearing housing and output shaft |
| **Upper region** | Arm mounting flange |
| **Encoder region** | MT6701 PCB and magnet, coaxial with output shaft |

The 120 mm target should accommodate the motor, transmission, bearing separation, and encoder without making the assembly unnecessarily tall. The actual height will be verified after selecting the bearings and laying out the transmission.

#### 10.6 Arm Mounting Interface

The rotating output shaft will terminate in a mounting flange for the robot's upper arm assembly.

Preliminary requirements:
* Flange centered on the J1 output axis.
* Rigid mechanical connection between flange and output shaft.
* Multiple fasteners to distribute arm loads.
* Removable arm assembly for maintenance.
* Sufficient clearance for the arm throughout its rotation.

Initial CAD assumption: Use a circular flange approximately 70 mm in diameter. Treat this as a starting point, not a finalized dimension. The bolt pattern and flange thickness will be selected after checking the arm's actual mounting geometry and fastener loads.

#### 10.7 Belt and Pulley Packaging

The preliminary J1 transmission uses a 6:1 synchronous belt reduction (retaining 6:1 rather than 5:1). A 20-tooth motor pulley drives a 120-tooth output pulley, providing the required reduction while keeping the motor pulley compact. With a 3 mm belt pitch, the calculated pulley pitch diameters are approximately 19.10 mm and 114.59 mm, respectively. At the target output speed of 10 RPM, the motor operates at approximately 60 RPM. Producing the estimated $1.52\text{ N}\cdot\text{m}$ output design torque requires approximately $0.281\text{ N}\cdot\text{m}$ of motor torque, assuming 90% transmission efficiency.

For preliminary CAD layout, the starting transmission specification uses:
* **Belt profile:** HTD 3M (3 mm tooth pitch, curvilinear tooth profile—preferred over generic trapezoidal belts for compact, low-speed positioning).
* **Belt width:** 9 mm (compromise between 6 mm and 15 mm widths to balance load capacity and axial space).
* **Belt pitch length & center distance:** For an open belt drive, approximate belt length is:
  $$L = 2C + \frac{\pi}{2}(D + d) + \frac{(D - d)^2}{4C}$$
  Solving for a standard 300 mm pitch-length belt gives a nominal center distance of:
  $$\boxed{C \approx 82.7\text{ mm} \rightarrow 83\text{ mm}}$$

The 120T pulley (~115 mm pitch diameter) fits within the $\varnothing 300\text{ mm}$ base footprint. These dimensions are preliminary CAD starting values—not a released manufacturing specification—and remain subject to manufacturer power/torque and tooth-loading ratings, actual belt catalog availability, tensioner adjustment, and CAD packaging verification.

Proposed physical arrangement inside the stationary J1 housing:
* Small 20T pulley on the NEMA 17 motor shaft.
* Larger 120T pulley connected to the output shaft.
* Belt running approximately horizontally between the two pulley axes.
* Adjustable motor bracket for belt tensioning and installation.
* Housing clearance around both pulleys and the belt.

#### 10.8 Encoder Mounting Space

The MT6701 will measure the actual J1 output shaft position.

Proposed arrangement:
* Magnet attached concentrically to the rotating output shaft.
* Encoder PCB fixed to the stationary housing.
* PCB and magnet faces aligned with the manufacturer's specified air gap.
* Access provided for wiring and encoder replacement.

The encoder should be located where the motor pulley and belt cannot interfere with its operation or magnetic measurement.

#### 10.9 Cable Routing and Rotation

The preferred J1 travel is $540^\circ$, so cable routing must accommodate more than one complete revolution.

The preliminary design will provide:
* A central or protected cable passage.
* A controlled cable loop with sufficient slack.
* Physical travel limits or an equivalent cable-protection arrangement.
* Home/limit switch mounting provisions.
* Clearance between moving cables and the belt transmission.

A $540^\circ$ rotation limit is not automatically safe for cables. The cable loop must be physically checked through the complete travel range. Continuous rotation would require a different solution, such as a slip ring.

#### 10.10 Preliminary Design Envelope Summary

| Feature | Preliminary Specification | Status |
| :--- | :--- | :--- |
| **Maximum base diameter** | $\varnothing 300\text{ mm}$ | Proposed |
| **Maximum J1 assembly height** | 120 mm | Proposed |
| **Output shaft location** | Center of base | Selected |
| **Output shaft orientation** | Vertical | Selected |
| **Bearing arrangement** | Two spaced bearings | Proposed |
| **Motor** | NEMA 17 | Selected candidate |
| **Motor orientation** | Vertical, shaft downward | Proposed |
| **Motor location** | Offset from output shaft (~83 mm nominal) | Selected layout |
| **Arm mounting flange** | $\varnothing 70\text{ mm}$ | Initial assumption |
| **Motor pulley** | 20 teeth (20T) | Selected |
| **Output pulley** | 120 teeth (120T) | Selected |
| **Reduction ratio** | 6:1 | Selected preliminary ratio |
| **Motor speed at 10 RPM output** | 60 RPM | Calculated |
| **Motor torque required** | $0.281\text{ N}\cdot\text{m}$ | Calculated, assuming $1.52\text{ N}\cdot\text{m}$ output torque and 90% efficiency |
| **Belt type** | Synchronous toothed belt | Selected |
| **Belt pitch** | 3 mm | Selected preliminary |
| **Belt profile** | HTD 3M | Preliminary selection |
| **Belt width** | 9 mm | Preliminary selection |
| **Belt length** | 402 mm | Preliminary selection (confirm catalog availability) |
| **Pulley center distance** | 83 mm | Calculated estimate (82.7 mm; adjustable in CAD) |
| **Belt location** | Inside J1 housing | Selected layout |
| **Encoder** | MT6701 | Selected candidate |
| **Encoder location** | Coaxial with output shaft | Selected layout |
| **Cable routing** | Protected passage and controlled loop | Requires validation |
| **Base material** | Plywood prototype; reinforced structure to be evaluated | TBD |

#### 10.11 Initial CAD Layout

Use the following reference datums:
* **Datum A:** Bottom mounting surface of the J1 assembly.
* **Datum B:** Vertical centerline of the output shaft.
* **Datum C:** Top surface of the arm mounting flange.

The first CAD model should contain simplified component envelopes rather than detailed parts:
1. $\varnothing 300\text{ mm}$ base outline.
2. Central output shaft axis.
3. Preliminary bearing housing.
4. NEMA 17 motor envelope.
5. Motor (20T) and output (120T) pulley envelopes at ~83 mm center distance.
6. HTD 3M (9 mm wide, 300 mm pitch length) timing belt path.
7. Top mounting flange ($\varnothing 70\text{ mm}$).
8. MT6701 PCB and magnet envelopes.
9. Cable passage and rotation-clearance envelope.

---

### Step 10 Conclusion

The preliminary J1 packaging concept uses a centered vertical output shaft, two spaced bearings, an offset stationary NEMA 17 motor driving a 20T/120T (6:1) HTD 3M belt transmission (9 mm wide, 300 mm pitch length, ~83 mm nominal center distance), an enclosed belt path, and a coaxial MT6701 output encoder within a $\varnothing 300\text{ mm}$ base and 120 mm height target.

Remaining validation items before release include confirming HTD 3M belt/pulley load ratings and 300 mm belt availability, verifying NEMA 17 running torque at 60 RPM, and checking actual center-distance adjustability and structural stability in CAD.

**Next:** Step 11 — Design the output shaft and bearing arrangement. Bearing spacing, shaft diameter, and housing dimensions will govern much of the remaining J1 layout.

### Step 11. Design the J1 Output Support and Bearing Arrangement

**Objective:** Create a bearing-supported rotating platform that carries the robot arm, supports the overturning loads, and rotates smoothly. The assembly should use the bearings already selected and predominantly 3D-printed structural components.

---

#### 11.1. Design Approach

Use a central locating bearing with four peripheral support rollers.

* The central bearing keeps the rotating platform concentric with the stationary base.
* Four peripheral bearings support the rotating platform around its outside edge.
* The peripheral bearings roll against a circular track underneath the rotating platform.
* Additional upper retaining rollers or a captured track prevent the platform from lifting when the arm's overturning moment unloads the opposite side.

This separates the two main jobs: the central bearing locates the rotation axis, while the peripheral rollers support the platform and resist overturning.

---

#### 11.2. Bearing Selection

Use the bearings already identified:

| Location | Bearing | Dimensions | Purpose |
| :--- | :--- | :--- | :--- |
| **Center** | `6807-2RS` | $35 \times 47 \times 7\text{ mm}$ | Radial locating bearing |
| **Peripheral supports** | `6001-2RS` | $12 \times 28 \times 8\text{ mm}$ | Support rollers |
| **Backup / prototyping** | `608-2RS` | $8 \times 22 \times 7\text{ mm}$ | Small, lower-load applications |

Selected arrangement:
* $1 \times \text{6807-2RS}$ central bearing.
* $4 \times \text{6001-2RS}$ lower support rollers.
* Provision for 2–4 upper retaining rollers, if needed after the retaining geometry is designed.

The `608` bearings are not part of the primary design. They are smaller and offer no compelling advantage for the main support arrangement.

---

#### 11.3. Central Bearing and Printed Locating Structure

The `6807` bearing has a 35 mm inner diameter and a 47 mm outer diameter.

Design the central assembly around a short, printed cylindrical locating boss:
* The stationary base contains a printed bearing housing that captures the bearing's outer race.
* A printed central boss attached to the rotating platform fits through the bearing's inner race.
* The bearing constrains radial movement and keeps the rotating platform centered.
* Printed shoulders and retaining features prevent the bearing from moving axially.

The central bearing is not the primary overturning-moment support. Its 7 mm width makes it unsuitable to rely on as the only support for the entire arm assembly.

The printed boss and housing need sufficient wall thickness and reinforcement to prevent deformation. The bearing fits must be tested with actual printed parts; do not assume a nominal 35 mm printed diameter will produce a proper bearing fit.

---

#### 11.4. Peripheral Support Rollers

Use four `6001-2RS` bearings positioned evenly around the central axis.

Preliminary layout:
* Four rollers spaced $90^\circ$ apart.
* Roller centerline radius: approximately 120 mm.
* Roller arrangement diameter: approximately 240 mm.
* Each bearing is mounted on a short, horizontal printed axle.
* The bearing outer race contacts a circular track underneath the rotating platform.

The roller axes should point radially toward the center of the platform. This allows the outer races to roll tangentially as the platform rotates.

Printed components:
* Four reinforced roller mounting brackets.
* Four short printed axle supports.
* A stationary circular support structure.
* A rotating circular track attached to the platform.

The printed axles should be supported on both sides by a fork-shaped bracket rather than being cantilevered from one side. This reduces bending and makes the printed support substantially stiffer.

---

#### 11.5. Preventing Platform Lift and Rocking

This is a critical part of the design.

The robot arm creates an overturning moment around the J1 axis. As the arm extends, the platform loads the rollers on one side more heavily and can unload the rollers on the opposite side.

Four rollers underneath the platform alone do not prevent that unloaded side from lifting.

Therefore, the design needs a captured circular track:
* Lower rollers support the platform from underneath.
* Upper retaining rollers constrain upward movement.
* The track is captured between the lower and upper rollers.
* The roller spacing and clearances must prevent excessive rocking without binding.

The retaining rollers can also use `6001` bearings, subject to checking their loads and packaging.

---

#### 11.6. Preliminary Load Considerations

The earlier J1 analysis estimated an overturning moment of approximately $20.92\text{ N}\cdot\text{m}$. Applying the previous 1.5 design factor gives:

$$M_{\text{design}} = 20.92(1.5) = 31.38\text{ N}\cdot\text{m}$$

For a support radius of 0.12 m, a simplified opposing-force couple is:

$$F = \frac{M_{\text{design}}}{2r} = \frac{31.38}{2(0.12)} = 130.8\text{ N}$$

This is the approximate force at each side of an opposing support couple, not the load on every bearing.

This calculation is only a preliminary sizing estimate. Actual individual roller loads depend on roller placement, track stiffness, platform stiffness, preload, and the arm's orientation.

---

#### 11.7. 3D-Printed Structural Components

The following components should be designed as printed parts:

| Component | Preliminary Construction |
| :--- | :--- |
| **Stationary base** | Reinforced printed housing or base plate |
| **Central bearing housing** | Printed cylindrical housing with retaining shoulders |
| **Central locating boss** | Short, reinforced printed cylindrical feature |
| **Rotating platform** | Printed structural plate with ribs |
| **Peripheral roller brackets** | Reinforced printed fork brackets |
| **Roller axles** | Short, double-supported printed axles |
| **Circular support track** | Printed track, with wear and stiffness evaluated |
| **Upper retaining structure** | Printed brackets and retaining rollers |
| **Arm mounting interface** | Reinforced printed mounting flange |

Use the selected structural print materials from the project material list. Bearing seats, axle supports, and mounting interfaces need sufficient material around them, generous fillets, and reinforcement ribs.

Do not rely on printed threads for heavily loaded bearing retention. Use the appropriate fasteners and inserts from the material/hardware plan.

---

#### 11.8. Design and Validation Requirements

Before finalizing the CAD model, verify:
1. The `6807` bearing is securely captured without distorting its races.
2. The printed central boss has an appropriate fit inside the bearing.
3. The four `6001` bearings are supported on both sides.
4. The circular track is concentric with the central bearing.
5. The track cannot lift out of the roller assembly.
6. The printed platform does not flex excessively under the overturning moment.
7. The printed roller supports do not bend or crack under their estimated loads.
8. The platform rotates without binding or excessive friction.
9. Bearing and track wear are acceptable for the intended operating life.

> **Important:** We still need actual bearing load ratings and printed-part strength estimates before claiming this arrangement is structurally adequate. A printed track also needs wear testing; the bearing outer races rolling directly on plastic may eventually wear or deform the track.

---

#### 11.9. Updated Step 11 Design Summary

| Feature | Selection |
| :--- | :--- |
| **Bearing architecture** | Central locator + 4 peripheral rollers |
| **Central bearing** | $1 \times \text{6807-2RS}$ |
| **Peripheral rollers** | $4 \times \text{6001-2RS}$ |
| **Central support** | Printed locating boss and housing |
| **Roller axles** | Printed, double-supported |
| **Rotating platform** | Reinforced printed structure |
| **Support track** | Printed circular track |
| **Lift prevention** | Captured track with upper retaining rollers |
| **Metal shafts** | None |
| **Main structural material** | Selected 3D-printing materials |

**Conclusion:** This is a reasonable architecture for a predominantly printed J1, but the printed roller axles and circular track are the two areas to scrutinize most carefully. The design should not proceed to final dimensions until their loads, deflection, and wear are checked. The next CAD task should be a cross-sectional layout showing the central bearing, rotating platform, lower rollers, upper retaining rollers, and captured circular track together to establish the actual load path before dimensioning individual parts.