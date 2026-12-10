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
| **J1 travel** | $350^\circ$ total, nominally $-175^\circ$ to $+175^\circ$ from calibrated home |
| **Maximum output speed** | 10 RPM |
| **Output acceleration** | $1.047\text{ rad/s}^2$ |
| **J1 motor** | STEPPERONLINE 17HS19-2004S NEMA 17 candidate; $42 \times 42 \times 47\text{ mm}$, approximately 390 g |
| **Motor holding torque** | $0.59\text{ N}\cdot\text{m}$; not an available-running-torque value |
| **Output feedback** | MT6701 magnetic encoder |
| **Home reference** | Stationary Hall sensor and rotating reference magnet |
| **Maximum assembly diameter** | $\varnothing 300\text{ mm}$ |
| **Maximum assembly height** | 120 mm |
| **Arm mounting flange target** | $\varnothing 70\text{ mm}$ |
| **Construction** | Predominantly 3D-printed |
| **Base configuration** | Freestanding |

The current fully extended horizontal-arm estimate gives:
* **Moving assembly mass:** 7.62 kg
* **Moving assembly horizontal center of mass:** Approximately 280 mm from J1
* **Static overturning moment:** Approximately $20.92\text{ N}\cdot\text{m}$

These are preliminary estimates based on the Phase 2 mass model. They are used for screening only; the mass model and center of mass must be replaced with CAD mass properties before structural sizing.

#### 10.2 Maximum Base Diameter

* **Preliminary design target:** $\varnothing 300\text{ mm}$

Using 300 mm as the maximum base diameter for the initial J1 design is a packaging target, not a validated stability limit. With the modeled $20.92\text{ N}\cdot\text{m}$ overturning moment, a circular 300 mm support footprint, and stationary mass centered over J1, the simplified static tipping threshold is $20.92/(9.81 \times 0.15) \approx 14.2\text{ kg}$ of stationary mass. If the provisional 1.5 stability factor is retained, the corresponding screening value is approximately 21.3 kg. These figures are not ballast requirements: they omit the actual base/support geometry, anchoring, combined center of mass, and any contribution from off-center stationary components. Recalculate stability from the final assembly and support polygon.

Those figures assume the stationary mass is centered at J1. The actual requirement must be recalculated using the complete robot's mass distribution and ground-contact geometry.

The base should therefore:
* Keep heavy stationary components close to the J1 axis.
* Place the power supply, drivers, and controller low in the base.
* Allow additional low-mounted ballast if the final stability analysis requires it.
* Provide a rigid mounting interface for the J1 assembly.

A 1/2-inch plywood plate may be used for an initial prototype, but its bending stiffness and local bolt-bearing strength must be checked. It should not be treated as validated structural support yet.

#### 10.3 Output Shaft Location

The J1 output axis will be located at the geometric center of the base.
* **Axis:** Vertical and coincident with the robot's main yaw axis.
* **Output:** Rotating upper-arm mounting flange on the bearing-supported platform.
* **Bearing plan:** A central 6807-2RS radial-locator candidate and eight 608-2RS peripheral rollers (four lower supports and four upper retainers) around a captured circular track.
* **Output structure:** Printed platform and locating boss are the current no-metal-shaft design direction; geometry and load capacity are not established.

The eight 608-2RS peripheral rollers are the selected J1 roller size and count; the central 6807-2RS remains a candidate. The complete arrangement is not structurally validated. Bearing reactions, axial and overturning load paths, preload/clearance, track stiffness and wear, printed axle bending, bearing retention, and platform/housing deflection remain unverified. It supersedes the earlier two-vertically-spaced-bearing concept for the current preliminary layout.

#### 10.4 Motor Location and Orientation

The NEMA 17 motor will be mounted stationary to the lower J1 housing, offset from the output shaft.

Proposed orientation:
* Motor body above its mounting bracket.
* Motor shaft pointing downward.
* Small drive pulley (20T) attached to the motor shaft.
* Larger driven pulley (120T) attached to the output shaft or its supported hub.

The motor should be mounted on a slotted motor bracket for coarse adjustment, belt installation, and tension. The selected catalog belt is Gates 405-3M-09, 405 mm pitch length and 9 mm wide, with 135 teeth. A belt tensioner is also planned: an idler pulley in a pocket in the housing provides fine tension adjustment. The idler diameter, center coordinates, smooth-back or toothed-side contact, locking method, and final three-pulley path are not defined. The 405 mm belt corresponds to a center distance of about 83.92 mm for a two-pulley layout only; the value is not automatically correct after adding an idler. The approximately 403.47 mm length is the geometric pitch length at C = 83.00 mm for screening. Belt tooth-load capacity remains to be checked against the manufacturer's tables.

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

The preliminary J1 transmission uses a 6:1 synchronous belt reduction. A 20-tooth motor pulley drives a 120-tooth output pulley, providing the required reduction while keeping the motor pulley compact. With a 3 mm belt pitch, the calculated pulley pitch diameters are approximately 19.10 mm and 114.59 mm, respectively. At the target output speed of 10 RPM, the motor operates at approximately 60 RPM. The output torque sizing estimate is $1.52\text{ N}\cdot\text{m}=1.5\times1.10\times0.9232\text{ N}\cdot\text{m}$, based on an assumed 10% allowance and not a validated required torque. The motor-shaft requirement is the calculated $0.281\text{ N}\cdot\text{m}$ at 90% belt efficiency, not evidence that the motor can deliver it. Resistive torque from bearings, belt, and cables must be measured on the assembled joint.

For preliminary CAD layout, the starting transmission specification uses:
* **Belt profile:** HTD 3M (3 mm tooth pitch, curvilinear tooth profile—preferred over generic trapezoidal belts for compact, low-speed positioning).
* **Belt width:** 9 mm (compromise between 6 mm and 15 mm widths to balance load capacity and axial space).
* **Belt pitch length & center distance:** For an open belt drive, approximate pitch length is:
  $$L = 2C + \frac{\pi}{2}(D + d) + \frac{(D - d)^2}{4C}$$
  At $C=83\text{ mm}$, this gives $L\approx403.47\text{ mm}$. A 300 mm belt is not compatible with this center distance. The Gates 405-3M-09 catalog belt corresponds to about C = 83.92 mm in a two-pulley layout only; its center distance and path must be recalculated after the idler is placed.

The 120T pulley (~115 mm pitch diameter) fits nominally within the $\varnothing 300\text{ mm}$ base footprint. These dimensions are preliminary CAD starting values—not a released manufacturing specification—and remain subject to manufacturer torque/tooth-loading ratings, actual belt catalog availability, tension adjustment, and CAD packaging verification.

Proposed physical arrangement inside the stationary J1 housing:
* Small 20T pulley on the NEMA 17 motor shaft.
* Larger 120T pulley connected to the output shaft.
* Belt running approximately horizontally between the two pulley axes.
* Adjustable motor bracket for belt tensioning and installation.
* Housing clearance around both pulleys and the belt.
* HTD 3M, 9 mm belt width as a candidate only; capacity and tooth engagement are not verified.

#### 10.8 Encoder Mounting Space

The MT6701 will measure the actual J1 output shaft position.

Proposed arrangement:
* Magnet attached concentrically to the rotating output shaft.
* Encoder PCB fixed to the stationary housing.
* PCB and magnet faces aligned with the manufacturer's specified air gap.
* Access provided for wiring and encoder replacement.

The encoder should be located where the motor pulley and belt cannot interfere with its operation or magnetic measurement.

#### 10.9 Cable Routing and Rotation

J1 travel is limited to $350^\circ$ total, nominally $-175^\circ$ to $+175^\circ$ from calibrated home. Cable routing must accommodate this complete range without stretching, pinching, or contacting the transmission or hard stops.

The preliminary design will provide:
* A central or protected cable passage.
* A controlled cable loop with sufficient slack.
* Software travel limits set inboard of the hard-stop contact points by a validated stopping-distance and tolerance margin.
* A Hall home-reference sensor and rotating magnet; this sensor is not a travel limit or hard stop.
* Positive mechanical hard stops on the stationary base and rotating platform at the nominal travel endpoints.
* Clearance between moving cables and the belt transmission.

The Hall sensor is the home reference; the MT6701 measures output angle. The MT6701 is an absolute single-turn encoder and does not track multi-turn position. It retains an absolute angle reading across power loss, but the controller still performs a startup Hall-reference homing sequence to verify the mechanical reference and establish calibrated zero. Since travel is limited to 350 degrees, every permitted position has a unique encoder angle. The hard stops are a tab on the rotating platform and a post on the base at each limit, leaving a 10-degree excluded zone opposite home. The Hall sensor is not an overtravel device and does not replace the hard stops.

#### 10.10 Preliminary Design Envelope Summary

In the status column, “preliminary” and “candidate” describe the current design direction only; they do not mean the component is procured, released, or validated.

| Feature | Preliminary Specification | Status |
| :--- | :--- | :--- |
| **Maximum base diameter** | $\varnothing 300\text{ mm}$ | Proposed |
| **Maximum J1 assembly height** | 120 mm | Proposed |
| **Output shaft location** | Center of base | Preliminary layout |
| **Output shaft orientation** | Vertical | Preliminary layout |
| **Bearing arrangement** | Central 6807 locator candidate + 8 peripheral 608-2RS rollers (4 lower, 4 upper) + captured track | Roller size/count selected; load path unvalidated |
| **Motor** | NEMA 17 | Candidate |
| **Motor orientation** | Vertical, shaft downward | Proposed |
| **Motor location** | Offset from output shaft (~83 mm nominal) | Preliminary layout |
| **Arm mounting flange** | $\varnothing 70\text{ mm}$ | Initial assumption |
| **Motor pulley** | 20 teeth (20T) | Preliminary candidate |
| **Output pulley** | 120 teeth (120T) | Preliminary candidate |
| **Reduction ratio** | 6:1 | Preliminary candidate |
| **Motor speed at 10 RPM output** | 60 RPM | Calculated |
| **Motor torque required** | $0.281\text{ N}\cdot\text{m}$ | Calculated, assuming $1.52\text{ N}\cdot\text{m}$ output torque and 90% efficiency |
| **Belt type** | Synchronous toothed belt | Preliminary concept |
| **Belt pitch** | 3 mm | Preliminary candidate |
| **Belt profile** | HTD 3M | Preliminary selection |
| **Belt width** | 9 mm | Preliminary selection |
| **Belt pitch length** | 405 mm catalog belt (Gates 405-3M-09, 135 teeth) | $403.47\text{ mm}$ geometric length at C = 83 mm; 83.92 mm center distance is a two-pulley catalog estimate only |
| **Pulley center distance** | Approximately 83 mm | Preliminary layout; adjust with selected belt |
| **Belt location** | Inside J1 housing | Preliminary layout |
| **Encoder** | MT6701 | Preferred J1 output-encoder candidate |
| **Encoder location** | Coaxial with output shaft | Preferred mounting concept |
| **J1 travel** | $350^\circ$ total, nominally $-175^\circ$ to $+175^\circ$ | Mechanical stops and usable software margin require validation |
| **Mechanical hard stops** | Base-to-platform stops at both travel endpoints | Geometry, strength, and stopping margin require validation |
| **Cable routing** | Protected passage and controlled loop for full travel | Requires validation |
| **Base mounting configuration** | Freestanding; final base footprint and mounting interface TBD | Requires stability and mounting validation |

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
6. HTD 3M, 9 mm timing-belt path using the Gates 405-3M-09 catalog belt; retain the two-pulley geometry as screening only and define the final three-pulley path.
7. Top mounting flange ($\varnothing 70\text{ mm}$).
8. MT6701 PCB and magnet envelopes.
9. Stationary Hall sensor, rotating reference magnet, and non-interfering detection clearance.
10. Cable passage, hard-stop geometry, and rotation-clearance envelope for the full 350-degree range.

---

### Step 10 Conclusion

The preliminary J1 packaging concept uses a centered vertical output axis and rotating platform supported by a central radial locator and peripheral rollers on a captured track, an offset stationary 17HS19-2004S NEMA 17 motor, a 20T/120T (6:1) HTD 3M belt drive, a coaxial MT6701 output encoder, and a separate stationary Hall sensor with rotating reference magnet. The envelope targets are $\varnothing 300\text{ mm}$ diameter and 120 mm height. The support concept and belt system are not validated; the Gates 405-3M-09, 9 mm-wide belt has 135 teeth, and the geometric pitch length is approximately 403.47 mm at C = 83 mm before idler integration.

Remaining validation items include bearing and track reactions, printed-part stresses and deflection, base stability, belt/tooth capacity and availability, motor torque at 60 RPM under the actual driver/supply conditions, hard-stop strength and stopping margin, cable safety through 350 degrees, Hall/encoder integration, and CAD/physical validation. The available NEMA 17 curve begins at 90 RPM and therefore does not verify torque at the 60 RPM required for 10 RPM J1 output.

**Next:** Step 11 — Validate the preliminary output-support concept and establish its load path. Do not treat the bearing layout, printed locating structure, or base as finalized.

### Step 11. Design the J1 Output Support and Bearing Arrangement

**Objective:** Create a bearing-supported rotating platform that carries the robot arm, supports the overturning loads, and rotates smoothly. Use the selected eight 608-2RS peripheral rollers; the central locating bearing remains a candidate.

---

#### 11.1. Design Approach

The current concept uses a central locating-bearing candidate with eight selected 608-2RS peripheral rollers. Bearing size/count selection does not establish that the components are load-rated or that the support arrangement is adequate.

* The central bearing keeps the rotating platform concentric with the stationary base.
* Four lower peripheral bearings support the rotating platform around its outside edge.
* Four upper peripheral bearings and the captured track prevent the platform from lifting when the arm's overturning moment unloads the opposite side.
* All eight peripheral bearings roll against the circular track assembly as the platform rotates.

This separates the two main jobs: the central bearing locates the rotation axis, while the peripheral rollers support the platform and resist overturning.

---

#### 11.2. Bearing Selection

J1 bearing plan (bearing ratings and load paths remain to be validated):

| Location | Bearing | Dimensions | Purpose |
| :--- | :--- | :--- | :--- |
| **Center** | `6807-2RS` | $35 \times 47 \times 7\text{ mm}$ | Radial locating bearing |
| **Peripheral supports and retainers** | `608-2RS` | $8 \times 22 \times 7\text{ mm}$ | Eight total: four lower supports and four upper retainers |

Current layout (bearing reactions and fit unvalidated):
* $1 \times \text{6807-2RS}$ central bearing.
* $8 \times \text{608-2RS}$ peripheral rollers: four lower supports and four upper retaining rollers.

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

Use eight `608-2RS` bearings (8 x 22 x 7 mm) as peripheral support: four lower and four upper around a horizontal annular flange on the rotating platform, at 90-degree spacing. The layout captures the flange between upper and lower rollers.

Preliminary layout:
* The lower and upper sets are each spaced $90^\circ$ apart.
* Each 608 bearing is mounted on an 8 mm axle matching the inner-race bore.
* Axles are supported on both sides rather than cantilevered.
* The actual roller pitch radius, flange thickness, and axle-support geometry are still to be set in CAD.
* The bearing outer races capture a horizontal annular flange on the rotating platform.

The roller axes should point radially toward the center of the platform. This allows the outer races to roll tangentially as the platform rotates.

Printed components:
* Reinforced brackets and axle supports for all eight rollers.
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

The upper retaining rollers use the other four 608-2RS bearings. Verify that their smaller envelope and load ratings are suitable for the captured-track geometry.

---

#### 11.6. Preliminary Load Considerations

The eight-roller layout is statically indeterminate. The governing planned checks are printed flange indentation or creep, 8 mm axle bending, housing deflection, and unequal load sharing; they are not screening checks of the steel bearing ratings. The checks will use hand calculations based on actual CAD dimensions, with FEA only if needed.

The existing $20.92\text{ N}\cdot\text{m}$ overturning estimate may be used only as an illustrative screening example. With $R_r=0.090\text{ m}$:

$$M_{ot}/(2R_r)=20.92/(2\times0.090)\approx116\text{ N}$$

This force is a simplified couple term, not a bearing load or a design reaction.

The estimated moving-arm weight is $7.62(9.81)\approx74.7\text{ N}$; this is separate from the overturning couple. Neither value establishes actual bearing reactions. Actual individual roller loads depend on roller placement, track stiffness, platform stiffness, preload/clearance, and arm orientation. Bearing ratings, life, reactions, and load sharing have not been verified.

Indicative static ratings are about 1370 N for 608-2RS, 2360 N for 6001-2RS, and 4100 N for 6807-2RS. Ratings vary by manufacturer and must be confirmed for the purchased parts. The 6001-2RS is a retained fallback, not the primary peripheral design.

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
| **Roller axles** | 8 mm axles, supported on both sides; axle material and support construction remain to be established |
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
3. All eight 608 bearings are retained securely, rotate freely, and fit their supports without race distortion.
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
| **Bearing architecture** | Central locator + 8 peripheral rollers (4 lower, 4 upper) |
| **Central bearing** | $1 \times \text{6807-2RS}$ |
| **Peripheral rollers** | $8 \times \text{608-2RS}$ |
| **Central support** | Printed locating boss and housing |
| **Roller axles** | 8 mm axles, supported on both sides |
| **Rotating platform** | Reinforced printed structure |
| **Support track** | Printed circular track |
| **Lift prevention** | Captured track with upper retaining rollers |
| **Metal shafts** | None |
| **Main structural material** | Selected 3D-printing materials |

**Conclusion:** This is an unvalidated support concept, not a confirmed suitable architecture. Before detailed dimensions are released, check the complete overturning/axial/radial load path, individual bearing reactions, preload and clearance, track stiffness and wear, printed axle bending, bearing retention, and platform/housing deflection. First CAD task: show the central bearing, rotating platform, lower rollers, upper retaining rollers, and captured track in one cross-section.

### Step 12. Design the Belt Transmission

See the concise [J1 transmission requirements](../requirements/transmission-requirements.md) for the current preliminary geometry, calculation assumptions, and verification checklist.

**Objective:** Design the synchronous toothed-belt drive for J1 to achieve the preliminary 6:1 reduction ratio, transmit the required torque smoothly, and fit within the J1 mechanical envelope.

---

#### 12.1. Preliminary Transmission Configuration

The current J1 concept uses a synchronous toothed-belt drive with a NEMA 17 motor and a preliminary 6:1 reduction. Pulley material and construction remain open until tooth, hub, fatigue, and attachment strength are checked.

| Feature | Preliminary Specification | Status |
| :--- | :--- | :--- |
| **Belt type** | Synchronous toothed belt | Design direction |
| **Belt profile** | HTD 3M | Preliminary selection |
| **Belt pitch** | 3 mm | Preliminary candidate |
| **Belt width** | 9 mm | Preliminary selection |
| **Motor pulley** | 20 teeth | Preliminary candidate |
| **Output pulley** | 120 teeth | Preliminary candidate |
| **Reduction ratio** | 6:1 | Preliminary candidate |
| **Motor speed at 10 RPM output** | 60 RPM | Calculated |
| **Required output torque** | $1.52\text{ N}\cdot\text{m}$ | Preliminary design value |
| **Required motor torque** | $0.281\text{ N}\cdot\text{m}$ | Calculated at 90% efficiency |
| **Pulley material** | 3D-printed engineering plastic | Candidate; strength unverified |
| **Belt pitch length** | 405 mm catalog belt (Gates 405-3M-09, 135 teeth) | Geometric two-pulley pitch length is about 403.47 mm at C = 83 mm |
| **Pulley center distance** | Approximately 83 mm | Preliminary layout |
| **Belt location** | Inside J1 housing | Preliminary layout |
| **Tensioning** | Adjustable motor mount | Proposed |

---

#### 12.2. Pulley Geometry

The pulley pitch diameters are calculated using:

$$D_p = \frac{N p}{\pi}$$

where:
* $D_p$ = pulley pitch diameter
* $N$ = number of pulley teeth
* $p$ = belt pitch

**Motor pulley:**

$$D_{p1} = \frac{20(3)}{\pi} = 19.10\text{ mm}$$

**Output pulley:**

$$D_{p2} = \frac{120(3)}{\pi} = 114.59\text{ mm}$$

The resulting reduction ratio is:

$$i = \frac{120}{20} = 6:1$$

The output pulley will be substantially larger than the motor pulley. This is acceptable within the proposed 300 mm maximum base diameter, but the pulley, bearing supports, housing walls, and belt clearance must all fit within the available envelope.

---

#### 12.3. Belt Length and Center Distance

For an open-belt arrangement, the approximate belt pitch length is:

$$L = 2C + \frac{\pi}{2}(D_1 + D_2) + \frac{(D_2 - D_1)^2}{4C}$$

Using:
* $C = 83\text{ mm}$
* $D_1 = 19.10\text{ mm}$
* $D_2 = 114.59\text{ mm}$

$$L \approx 403.47\text{ mm}$$

The two-pulley geometric pitch length is approximately 403.47 mm at C = 83.00 mm. The 405 mm catalog belt (Gates 405-3M-09, 135 teeth) corresponds to about C = 83.92 mm in a two-pulley layout only. This center distance is not automatically correct once an idler is included.

At 60 RPM motor speed, the 20T pulley gives a nominal belt linear speed of approximately $60\text{ mm/s}$ using the 3 mm pitch. At C = 83 mm in a no-idler layout, the small-pulley wrap angle is approximately $110^\circ$, or about 6.10 teeth geometrically in contact; this value is marginal and is not an effective-tooth or torque-capacity rating. Adding the planned idler may not fix wrap and must not be assumed to do so. The final three-pulley path, wrap angle, idler contact side, and tooth load remain open. For $1.52\text{ N}\cdot\text{m}$ at the 120T pulley pitch radius, the ideal net belt-tension difference is approximately $26.5\text{ N}$. Pretension adds radial load, and actual tight/slack-side tensions require the selected belt manufacturer's tables.

---

#### 12.4. Printed Pulley Design

Both pulleys will be 3D-printed rather than purchased metal pulleys.

The design should include:
* Correct HTD 3M tooth geometry.
* Sufficient pulley width for the selected 9 mm belt.
* Flanges or another suitable belt-retention feature.
* A secure connection between the motor pulley and the NEMA 17 motor shaft.
* A secure connection between the output pulley and the printed rotating output assembly.
* Adequate material around the pulley hub to resist cracking and deformation.

The output pulley is the more demanding component because it transmits the reduced motor torque to the rotating J1 assembly. Its hub and attachment features must be designed to prevent slipping or cracking under repeated loading.

---

#### 12.5. Motor Mount and Belt Tensioning

The NEMA 17 motor will be mounted vertically with its shaft pointing downward, as proposed in Step 10.

The motor mount should:
* Be rigidly connected to the stationary J1 housing.
* Allow small adjustments to the motor position.
* Provide enough movement to install and tension the belt.
* Maintain pulley alignment during operation.
* Prevent belt tension from bending or shifting the motor mount.

An adjustable slotted motor bracket is a suitable preliminary design. The motor should be secured with mechanical fasteners rather than relying on printed threads alone.

---

#### 12.6. Design Validation Requirements

Before finalizing the transmission, verify:
1. **Belt capacity:** Confirm that the selected HTD 3M belt and 9 mm width can transmit the required torque at the intended operating speed.
2. **Tooth loading:** Check the number of teeth engaged on the 20T motor pulley and verify that the belt can handle the resulting tooth forces.
3. **Printed pulley strength:** Evaluate the output pulley hub, tooth strength, print orientation, and resistance to layer separation.
4. **Pulley attachment:** Verify that both pulleys remain securely attached to their respective shafts.
5. **Belt alignment:** Ensure the motor and output pulleys are parallel and their pitch planes are aligned.
6. **Tensioning:** Provide sufficient adjustment to install and tension the selected belt without excessive loading on the printed supports.
7. **Clearance:** Confirm that the approximately 115 mm output pulley fits inside the J1 housing without interfering with the bearings, encoder, or other components.

> **Important Design Limitation:** The $1.52\text{ N}\cdot\text{m}$ output torque is a preliminary J1 yaw-drive design value, not a verified continuous operating torque. The $0.281\text{ N}\cdot\text{m}$ motor screen assumes 90% transmission efficiency and omits unmodeled rotating parts. The candidate motor's available torque at 60 RPM is not established by the available curve, which begins at 90 RPM. Belt capacity, effective tooth engagement, pretension, printed pulley strength, and actual pulley attachment are unverified.

### Step 13. Design the Motor Mounting System

**Objective:** Design the mounting arrangement and bracket for the J1 drive motor to maintain pulley alignment, resist belt tension, allow belt installation and tension adjustment, and fit within the J1 mechanical envelope.

---

#### 13.1. Motor Selection and Orientation

The J1 drive motor will be a NEMA 17 stepper motor, with the STEPPERONLINE `17HS19-2004S` retained as the preliminary candidate.

The vendor-published torque curve is for the `17HS19-2004S1`, described by the vendor as an updated version with a 1 m cable and connector. An open item is to verify that the winding and torque characteristics of the 17HS19-2004S and 17HS19-2004S1 are equivalent before applying the S1 curve. The curve begins at 90 RPM and does not cover 60 RPM. The NEMA 17 plus TMC2209 pairing remains a candidate until a loaded bench test confirms it.

The proposed mounting arrangement is:
* Motor mounted vertically inside the stationary J1 housing.
* Motor shaft pointing downward.
* HTD 3M motor pulley attached to the motor shaft.
* Motor body supported by a rigid, 3D-printed mounting bracket.
* Motor positioned approximately 83 mm from the central J1 output axis, based on the preliminary belt layout.

The downward-facing motor shaft allows the timing belt and pulleys to occupy the space below the motor mounting plane. This arrangement also keeps the motor stationary while the output pulley drives the rotating J1 assembly.

---

#### 13.2. Motor Mounting Bracket

The motor bracket will be predominantly 3D-printed and attached to the stationary J1 base structure.

The bracket should incorporate:
* A standard NEMA 17 mounting pattern.
* Four motor mounting holes compatible with the motor's front mounting face.
* A central clearance opening (and pilot boss relief) for the motor shaft and pulley.
* Sufficient structural thickness around the mounting holes.
* Reinforcement ribs or gussets to limit bracket deflection.
* An adjustable mounting arrangement for belt installation and tensioning.

The bracket must resist the belt forces without allowing the motor to rotate, shift, or tilt during operation.

---

#### 13.3. Belt Tension Adjustment

The motor mount will use slotted mounting holes or an equivalent linear adjustment mechanism.

The adjustment should allow the motor to move slightly toward or away from the output pulley. This provides two functions:
1. Allows the timing belt to be installed without forcing it over the pulley teeth.
2. Allows belt tension to be adjusted after installation.

The motor slot provides coarse adjustment for belt installation and baseline tension. A separate idler pulley in a pocket in the housing is planned for fine tension adjustment. The idler diameter, center coordinates, smooth-back or toothed-side contact, locking method, resulting three-pulley belt path, wrap angle, and slot range are not yet defined.

Once the desired tension is established, the motor bracket must be securely clamped to the stationary base using mechanical fasteners. The adjustment slots should be oriented along the line connecting the motor and output pulley centers.

---

#### 13.4. Printed Material and Construction

The motor bracket will be 3D-printed using an engineering plastic suitable for structural loading.

| Component | Proposed Material | Purpose |
| :--- | :--- | :--- |
| **Motor mounting bracket** | PET-CF or PC | Structural support and stiffness |
| **Reinforcement ribs** | Integral printed features | Reduce bending and twisting |
| **Motor mounting fasteners** | Metal screws | Secure motor to bracket |
| **Base attachment** | Metal screws and inserts or through-bolts | Secure bracket to stationary structure |

PET-CF is a preliminary choice because of its stiffness. PC is another candidate where toughness and impact resistance are more important. Actual suitability depends on the specific filament, print orientation, and operating temperature.

Metal fasteners and inserts will be used at critical mounting interfaces rather than relying on printed threads alone.

---

#### 13.5. Mechanical Design Requirements

The motor mounting system must satisfy the following requirements:
* Maintain motor-to-output pulley alignment.
* Resist belt tension without excessive deformation.
* Prevent motor movement during acceleration and deceleration.
* Provide adequate clearance for the motor body, shaft, and pulley.
* Allow belt installation and tension adjustment.
* Provide access to motor mounting fasteners.
* Avoid interference with the encoder, bearings, rotating platform, and housing.
* Keep the motor and its wiring stationary relative to the J1 base.

---

#### 13.6. CAD Implementation

The initial CAD model should include:
1. NEMA 17 motor envelope using the selected motor's actual dimensions.
2. Four-hole NEMA 17 mounting pattern.
3. Central shaft and pulley clearance opening.
4. Printed mounting bracket with reinforcement ribs.
5. Adjustable mounting slots oriented along the pulley centerline.
6. Fastener access and clearance.
7. Motor pulley positioned in the same plane as the output pulley.

The bracket should be modeled as a separate component so its geometry can be revised without modifying the main J1 housing.

**Design decision:** Use a vertically mounted, downward-facing NEMA 17 with a rigid, adjustable, 3D-printed motor bracket. Use linear slots for belt tension adjustment.

> **Important:** Do not finalize bracket thickness or rib dimensions yet. Those should be checked against the actual belt tension and pulley loading. Also, avoid making the bracket unnecessarily flexible just to obtain belt tension; the adjustment should come from controlled translation, not bending the printed part.

### Step 14. Design the Encoder Mounting System

**Objective:** Design the MT6701 output-angle mounting, separate Hall home reference, two-pass homing provisions, and mechanical hard stops for J1.

---

#### 14.1. Encoder Selection and Measurement Location

The MT6701 magnetic rotary encoder will be used as the preliminary J1 output-position sensor.

The encoder will measure the actual rotation of the J1 output assembly rather than relying on motor rotation. This is important because motor-side measurements cannot detect belt slippage, pulley movement, or other transmission errors downstream of the motor.

The proposed arrangement is:
* A diametrically magnetized permanent magnet attached concentrically to the J1 output shaft.
* The MT6701 sensor PCB mounted to the stationary J1 housing.
* The sensor positioned coaxially with the output shaft.
* A controlled axial gap maintained between the magnet and sensor.
* A protective enclosure or cover to prevent physical contact and contamination.

---

#### 14.2. Magnet Mounting

The encoder magnet will rotate with the J1 output shaft.

The magnet mounting feature should:
* Hold the magnet concentrically with the output shaft.
* Prevent magnet movement during acceleration and deceleration.
* Maintain the correct magnet orientation.
* Keep the magnet centered over the MT6701 sensing element.
* Allow magnet removal or replacement if necessary.

A small 3D-printed magnet holder can be integrated into the rotating output assembly. The holder should provide a secure mechanical fit without relying entirely on adhesive.

> **Important:** The MT6701 requires a suitable diametrically magnetized magnet. A generic axially magnetized disc magnet is not an interchangeable substitute. The magnet dimensions, magnetic strength, and allowable air gap must be checked against the encoder datasheet.

---

#### 14.3. Sensor PCB Mounting

The MT6701 PCB will be attached to the stationary J1 housing using a dedicated 3D-printed mounting bracket.

The bracket should include:
* PCB mounting holes matching the selected breakout board.
* A central opening for the output shaft and magnet.
* Adjustment provisions for centering the sensor over the magnet.
* Axial adjustment or shimming to establish the required magnet-to-sensor gap.
* Protection against accidental contact with the rotating assembly.

The PCB must remain stationary while the magnet rotates above it. The mounting bracket should be stiff enough to prevent vibration or movement from changing the encoder alignment.

---

#### 14.4. Encoder Alignment and Clearance

Correct alignment is essential for reliable magnetic angle measurement.

The following conditions must be maintained:
1. The magnet and sensor must share the same rotational axis.
2. The magnet must be centered over the sensor's active sensing element.
3. The axial gap must remain within the manufacturer's specified operating range.
4. The magnet must not contact the PCB or sensor components.
5. The mounting arrangement must prevent the sensor from moving relative to the stationary housing.

The MT6701 is an absolute 14-bit, single-turn encoder with no multi-turn tracking. The nominal magnet-to-chip gap is 1 mm. Concentricity and gap tolerance must be controlled; the final magnet dimensions and board mounting details remain open.

---

#### 14.5. Hall-Effect Home Reference

Use a non-contact Hall sensor fixed to the stationary J1 housing and a separate reference magnet attached to the rotating J1 platform. The magnet/sensor pair must remain mechanically clear throughout rotation. The Hall sensor is the primary homing reference; the coaxial MT6701 remains the separate output-position sensor.

Initially use a 5 mm diameter x 3 mm thick neodymium magnet, one pole facing the sensor, with a nominal 3 mm air gap and an adjustable sensor mount. The reference is detected by the first LOW transition during a slow final approach in a fixed direction. The switching position depends on magnet geometry, orientation, and field strength; the sensor is not assumed most accurate when centered over the magnet path, and the switching point must be measured. The reference is seen only once in the 350-degree range and must sit far enough from both hard stops to be approached from either side.

On startup, the controller is UNHOMED and motion is disabled. It checks that the MT6701 reading is valid. With a valid reading, it uses the calibrated encoder position to choose a direction toward the Hall reference without approaching a hard stop, then performs a slow two-pass sequence: approach, back off until release and reposition for the fixed final-approach direction, and re-approach slowly. It latches the MT6701 reading as calibrated home and enables normal motion with software limits inboard of the stops.

If the encoder reading is invalid, motion remains disabled and a controlled recovery is required: clear the fault, reposition the joint by hand with the motor unpowered, and repeat startup. No automatic search is permitted without a valid encoder reading. Software limits do not protect the joint when the encoder is unavailable; the hard stops are the only protection, so no powered motion is allowed in that state.

Mechanical hard stops shall constrain total travel to 350 degrees, nominally −175 to +175 degrees from calibrated home, with a tab on the rotating platform contacting a post on the stationary base at each limit. The 10-degree excluded zone opposite home remains outside the permitted range. Since this range is less than one revolution, each permitted position maps to a unique MT6701 single-turn angle relative to the calibrated home offset. The controller sets software limits inboard of the hard stops. The Hall sensor is not a hard stop, software limit, E-stop, or cable-winding protection. Tab and post strength remain to be verified.

---

#### 14.6. Electrical and Control Interface

The MT6701 will provide angular position feedback to the J1 controller.

The preliminary encoder specifications include:
* 14-bit angular measurement resolution (16,384 positions per revolution).
* Non-contact magnetic position sensing.
* Digital communication options, depending on the selected breakout board.
* Direct measurement of the J1 output angle.

The selected breakout board must be checked for its actual interface, supply voltage, output configuration, and pinout before designing the PCB mounting and wiring. The encoder's nominal resolution should not be confused with absolute measurement accuracy. Actual accuracy depends on magnet alignment, air gap, magnetic field quality, and sensor calibration.

The bare A3144 is rated for 4.5 to 24 V supply and has an open-collector output. It cannot run from the Teensy's 3.3 V rail. The planned interface is to power it from 5 V and pull its output up to 3.3 V so the GPIO sees only 3.3 V. If a breakout module is used, any on-board pull-up must also be to 3.3 V, not 5 V. The module output stage, pull-up arrangement, polarity, pinout, and active state must be verified on the bench with the target magnet. No J1 GPIO pin assignment is established. The ROS2 homing component is currently hardware-independent and is not connected to a GPIO, motor driver, or MT6701 interface.

---

#### 14.7. Printed Components and Materials

| Component | Proposed Material | Purpose |
| :--- | :--- | :--- |
| **Magnet holder** | PC or PET-CF | Secure magnet to rotating assembly |
| **Sensor mounting bracket** | PET-CF | Maintain sensor alignment |
| **Encoder protective cover** | PETG or PC | Protect PCB and magnet |
| **Hall sensor bracket** | PET-CF or PC | Secure stationary Hall module |
| **Hall reference-magnet holder** | PC or PET-CF | Secure separate magnet to rotating platform |

Use separate magnets for the MT6701 position encoder and Hall home reference unless testing proves a combined magnetic arrangement does not degrade either sensor. Verify field interaction and detection geometry. Metal fasteners/inserts may secure PCBs and loaded brackets; do not rely on printed threads for highly loaded joints.

---

#### 14.8. CAD Implementation

The initial CAD model should include:
1. A concentric magnet mounting feature on the rotating output assembly.
2. A printed magnet holder compatible with the selected magnet.
3. A stationary MT6701 PCB mounting bracket.
4. Adjustment provisions for radial centering and axial air-gap setting.
5. Clearance between the rotating magnet holder and stationary sensor PCB.
6. A protective encoder cover.
7. A stationary Hall sensor and bracket.
8. A separate rotating home-reference magnet and non-contact clearance envelope.
9. Mechanical hard stops at the nominal −175° and +175° endpoints, designed for credible overtravel loads.
10. Cable-routing provisions for the encoder, Hall sensor, and full 350-degree rotation range.

The encoder should be modeled as a separate assembly so its position can be adjusted without redesigning the main output shaft or housing.

**Design decision:** Use an MT6701 mounted coaxially with the J1 output, a separate Hall sensor/magnet pair for home reference, and mechanical hard stops limiting total travel to 350 degrees. The MT6701 magnet rotates with the output; both sensor PCBs remain stationary. Do not include a J1 microswitch, switch actuator, or mechanical homing cam.

The exact magnets, breakout boards, air gaps, Hall sensor polarity, safe electrical interface, and detection positions remain to be established and bench-verified.

---

#### 14.9. Design Validation Requirements

Before finalizing the encoder mounting system, verify:
* Magnet type and dimensions are compatible with the MT6701.
* Magnet-to-sensor spacing is within the manufacturer's specified range.
* Magnet and sensor are sufficiently concentric.
* The magnet holder cannot loosen during repeated rotation.
* The sensor bracket maintains alignment under vibration.
* The encoder wiring does not interfere with the rotating assembly.
* The sensor produces a consistent absolute single-turn angle measurement throughout the 350-degree range.
* The Hall sensor reliably detects the reference magnet through the complete speed/air-gap tolerance range and gives repeatable home readings with the selected approach direction.
* Hard stops restrict travel to the nominal −175° and +175° endpoints and withstand the credible overtravel loads without loosening or damaging the assembly.
* Software limits stop motion inboard of hard-stop contact by the validated stopping-distance and tolerance margin.
* No magnet/sensor/bracket contact or interference occurs over the full travel.
* Electrical levels and active polarity are verified before connection to the controller.
* Filtering rejects brief noise without missing valid transitions at homing speed.
* Homing fails safely on missed/stuck-active sensor, timeout, invalid encoder, or E-stop/watchdog interruption.
* The homing sequence succeeds only after a confirmed stop and encoder-reference capture.

> **Important Travel-Control Distinction:** The Hall sensor establishes a reference only. Software travel limits are enabled only after a valid reference and are set inboard of independent mechanical hard stops. Both remain distinct from the E-stop/watchdog. Validate the cable loop throughout the full travel range; neither the Hall sensor nor software limits physically prevent overtravel or cable damage.

### Step 15. Design the Structural Components

**Objective:** Define the modular 3D-printed structural components, materials, interfaces, and assembly requirements for J1 to carry operating loads, preserve alignment, and support iterative CAD and prototyping.

The J1 assembly will use a predominantly 3D-printed structural design. The base, bearing housing, motor bracket, shaft support, arm mounting flange, encoder bracket, and belt guards will be designed as separate components where practical to simplify printing, assembly, and future modifications.

The structural design must support the rotating robot assembly, maintain bearing and pulley alignment, and resist the forces generated during operation.

---

#### 15.1. Base Plate

The base plate will provide the stationary mounting structure for the entire J1 assembly.

Preliminary design requirements:
* Maximum outside diameter of approximately 300 mm.
* Mounting provisions for the bearing housing and motor bracket.
* Adequate stiffness to prevent excessive deflection.
* Through-holes or reinforced mounting points for attachment to the supporting surface.
* Cable-routing openings for motor and encoder wiring.
* Sufficient clearance for the rotating assembly.

**Material:** PET-CF or PC for a printed structural base. A plywood plate may be retained as an initial prototype mounting fixture.

The base plate should incorporate ribs or other reinforcement features rather than relying exclusively on a thick, flat printed disk.

---

#### 15.2. Bearing Housing

The bearing housing will support the central J1 output assembly and maintain alignment between the rotating and stationary components.

The design should include:
* Accurate bearing mounting seats.
* Adequate material surrounding the bearing interfaces.
* Mechanical bearing retention features.
* Alignment features for the output shaft.
* Mounting provisions connecting the housing to the base plate.
* Clearance for the belt transmission and output pulley.

**Material:** PET-CF or PC.

Bearing seats should be designed around the actual bearing dimensions and verified after printing. Avoid relying on printed threads or friction alone to retain highly loaded bearings. Use appropriate shoulders, retaining plates, and metal fasteners.

---

#### 15.3. Motor Bracket

The motor bracket will support the vertically mounted NEMA 17 motor with its shaft pointing downward.

The bracket should include:
* Standard NEMA 17 mounting pattern.
* Motor shaft and pulley clearance.
* Adjustable mounting slots for belt installation and tensioning.
* Reinforcement ribs to resist bending.
* Secure attachment points to the stationary base.

**Material:** PET-CF or PC.

The bracket must remain sufficiently rigid to maintain pulley alignment under belt tension.

---

#### 15.4. Output Shaft Support

The output shaft support will connect the rotating J1 platform to the bearing arrangement.

The design must:
* Maintain concentricity with the J1 rotational axis.
* Transfer radial, axial, and overturning loads into the bearing support structure.
* Provide secure attachment to the output pulley.
* Provide mounting provisions for the rotating platform and arm interface.
* Accommodate the MT6701 magnet holder.

The shaft support will be predominantly 3D-printed, with metal bearings and fasteners used where required.

**Material:** PC or PET-CF, subject to structural validation.

The printed shaft geometry and bearing arrangement must be evaluated for bending, torsion, deformation, and stress concentrations. Do not assume that a printed shaft is suitable simply because its nominal diameter is large enough.

---

#### 15.5. Arm Mounting Flange

The arm mounting flange will connect the rotating J1 assembly to the robot's upper structure.

The preliminary flange diameter is 70 mm.

Design features should include:
* Symmetrical mounting holes.
* Adequate material around fastener locations.
* A concentric interface with the output shaft support.
* Sufficient thickness and reinforcement to resist overturning loads.
* Accessible fasteners for assembly and maintenance.

**Material:** PC or PET-CF.

Through-bolts or metal inserts should be used at highly loaded connections. The flange should distribute loads into the rotating structure rather than concentrating them around a few printed screw holes.

---

#### 15.6. Encoder Bracket

The encoder bracket will support the stationary MT6701 PCB and Hall-effect home sensor.

It should provide:
* Coaxial alignment with the output shaft.
* Adjustment provisions for the MT6701 magnet-to-sensor gap.
* Mounting holes for the encoder PCB.
* A separate mounting location for the Hall-effect sensor.
* Protected cable-routing features.
* Clearance from the rotating magnet holder.

**Material:** PET-CF or PETG.

The bracket should be removable so the encoder can be accessed and recalibrated without disassembling the entire J1 mechanism.

---

#### 15.7. Belt Guards

A protective belt guard will be incorporated around the synchronous belt and pulleys where practical.

The guard should:
* Prevent accidental contact with moving belt components.
* Protect the belt from debris.
* Allow access for belt installation and tension adjustment.
* Avoid interfering with the rotating output assembly.
* Include removable sections for maintenance.

**Material:** PETG or PC.

The guard is primarily a protective enclosure and does not need to carry significant structural loads.

---

#### 15.8. Material Selection Summary

| Component | Proposed Material | Primary Consideration |
| :--- | :--- | :--- |
| **Base plate** | PET-CF / PC | Structural stiffness |
| **Bearing housing** | PET-CF / PC | Bearing retention and alignment |
| **Motor bracket** | PET-CF / PC | Stiffness under belt tension |
| **Output shaft support** | PC / PET-CF | Strength and torsional rigidity |
| **Arm mounting flange** | PC / PET-CF | Load distribution |
| **Encoder bracket** | PET-CF / PETG | Dimensional stability and alignment |
| **Belt guard** | PETG / PC | Protection and accessibility |
| **Prototype components** | PLA / PLA-CF | Fit and geometry verification |

Material selection will ultimately depend on the specific filament properties, print orientation, infill strategy, wall thickness, and operating temperature.

---

#### 15.9. General Structural Design Requirements

The structural components should satisfy the following requirements:
1. Maintain alignment between the output shaft, bearings, pulleys, and encoder.
2. Resist the radial, axial, and overturning loads applied to J1.
3. Minimize structural deflection under operating loads.
4. Provide sufficient reinforcement around mounting holes and bearing seats.
5. Allow practical assembly, disassembly, and maintenance.
6. Minimize unnecessary material and rotating mass.
7. Use metal fasteners, bearings, and inserts at critical interfaces.
8. Avoid relying on unsupported printed threads for highly loaded connections.

---

#### 15.10. CAD Implementation

The structural components should initially be modeled separately and then assembled into the complete J1 mechanism.

The CAD assembly should include:
* Stationary base plate and bearing housing.
* Central output shaft and rotating support structure.
* NEMA 17 motor and adjustable bracket.
* Printed motor and output pulleys.
* Timing belt and protective guard.
* Arm mounting flange.
* MT6701 encoder and Hall-effect homing sensor.
* Fasteners, inserts, and bearing retention features.

**Design decision:** Use a predominantly 3D-printed structural assembly, with PC and PET-CF as the primary functional material candidates. PETG will be used for protective and less heavily loaded components, while PLA and PLA-CF will primarily support prototyping and fit verification.

> **Important Before Moving to Step 16:** We still need to resolve the exact bearing arrangement and output shaft geometry. Those decisions determine the central housing, shaft support, rotating platform, and base geometry. Do not finalize all these printed components independently before establishing their load paths and interfaces.
