### J1 CAD Modeling Plan

* **Quick preliminary model:** Minimum geometry needed to show Professor Das the intended J1 architecture.
* **Final design model:** Complete set of custom parts and purchased-component representations needed for the mechanically developed J1 assembly.

> The preliminary model should not force us to commit to unvalidated bearing or transmission details.

---

#### 1. Quick Preliminary CAD Model

* **Target:** Professor feedback
* **Goal:** Show the overall arrangement of the motor, pulleys, belt, bearing support concept, and rotating platform.

##### Custom Part Files (8)

| # | Part File | What to Model |
| :--- | :--- | :--- |
| 1 | `J1_Base.ipt` | Simple stationary cylindrical base/housing |
| 2 | `J1_Rotating_Platform.ipt` | Circular rotating plate with arm mounting surface |
| 3 | `J1_Motor_Mount.ipt` | Simplified motor mounting bracket |
| 4 | `J1_Output_Pulley.ipt` | Large 120T driven pulley |
| 5 | `J1_Motor_Pulley.ipt` | Small 20T driving pulley |
| 6 | `J1_Central_Bearing_Concept.ipt` | Simplified representation of the proposed central bearing location |
| 7 | `J1_Peripheral_Roller_Concept.ipt` | Eight-roller concept: four lower 608-2RS supports and four upper 608-2RS retainers, at 90-degree spacing |
| 8 | `J1_Belt.ipt` | Simplified timing belt connecting both pulleys |

##### Purchased-Component Representations (3)

| Component | Representation |
| :--- | :--- |
| **NEMA 17 motor** | Simplified motor body and shaft |
| **MT6701 encoder** | Small PCB block and magnet |
| **Hall sensor** | Small sensor block and reference magnet |

**Total:** 11 modeled objects, consisting of eight custom parts and three purchased-component representations. Some objects, such as the peripheral roller concept, can be patterned multiple times in the assembly.

##### Deliberate Omissions for This Version

* No detailed bearing retainers.
* No detailed roller axles.
* No finalized support raceway.
* No threads or detailed fasteners.
* No detailed electrical wiring.
* No finalized idler dimensions or mounting hardware. An idler pocket and slotted motor mount exist in the CAD direction, so the omission of a belt-tensioning mechanism is now partly resolved; idler geometry and locking details remain open.

> **Deliverable Note:** The screenshot should show an isometric view and ideally a top view.

---

#### 2. Final J1 CAD Model

* **Target:** December 11 submission
* **Scope:** Complete mechanical breakdown, including the components that the preliminary model deliberately omits.

##### A. Custom Structural Parts (Working Breakdown)

| # | Part File | Function |
| :--- | :--- | :--- |
| 1 | `J1_Base.ipt` | Stationary base structure |
| 2 | `J1_Rotating_Platform.ipt` | Rotating structural platform |
| 3 | `J1_Arm_Interface.ipt` | Connects the robot's J2 structure to the platform |
| 4 | `J1_Motor_Mount.ipt` | Supports and positions the NEMA 17 |
| 5 | `J1_Output_Pulley.ipt` | Driven 120T pulley |
| 6 | `J1_Motor_Pulley.ipt` | Driving 20T pulley |
| 7 | `J1_Pulley_Hub.ipt` | Connects output pulley to rotating platform, if separate |
| 8 | `J1_Central_Bearing_Retainer.ipt` | Locates or retains the central bearing, if required |
| 9 | `J1_Roller_Support.ipt` | Supports peripheral rollers |
| 10 | `J1_Roller_Axle.ipt` | Supports each peripheral roller |
| 11 | `J1_Support_Raceway.ipt` | Provides a defined rolling surface |
| 12 | `J1_Upper_Retainer.ipt` | Prevents platform lift-off |
| 13 | `J1_Encoder_Mount.ipt` | Supports stationary MT6701 PCB |
| 14 | `J1_Homing_Sensor_Mount.ipt` | Supports stationary Hall sensor |
| 15 | `J1_Cable_Guide.ipt` | Guides wiring through or around the rotating joint |
| 16 | `J1_Belt_Guard.ipt` | Protects the belt and pulleys, if needed |
| 17 | `J1_Idler_Pulley.ipt` | Fine-adjustment belt tension idler, if a separate pulley is required |
| 18 | `J1_Idler_Mount.ipt` | Housing pocket or adjuster for the idler |
| 19 | `J1_Hard_Stop_Tab.ipt` | Rotating-platform contact tab |
| 20 | `J1_Hard_Stop_Post.ipt` | Base contact post, or one combined part may represent each limit |

> Some of these may eventually be combined into one printed component. Keep them separate initially so their geometry and function are clear.

##### B. Purchased-Component Representations (Up to 14)

| # | Component | Design Information |
| :--- | :--- | :--- |
| 1 | **NEMA 17 motor** | `17HS19-2004S` |
| 2 | **6807-2RS bearing** | $35 \times 47 \times 7\text{ mm}$; central locating role is still to be validated |
| 3 | **608-2RS bearings** | Primary peripheral layout: eight bearings, $8 \times 22 \times 7\text{ mm}$, four lower and four upper on 8 mm axles supported on both sides |
| 4 | **6001-2RS bearings** | Retained fallback, $12 \times 28 \times 8\text{ mm}$ |
| 5 | **HTD-3M timing belt** | Gates 405-3M-09; 405 mm catalog belt, 9 mm wide, 135 teeth, 3 mm pitch |
| 6 | **Idler pulley** | Pocket-mounted belt tensioner; diameter and details open |
| 7 | **MT6701 encoder PCB** | 14-bit absolute single-turn output-angle measurement; nominal 1 mm magnet-to-chip gap |
| 8 | **Encoder magnet** | Diametrically magnetized; dimensions and final magnet type remain open |
| 9 | **Hall sensor module or bare A3144** | Homing reference; 4.5--24 V supply, open-collector output; plan 5 V supply and 3.3 V pull-up |
| 10 | **Homing magnet** | Initially 5 mm diameter x 3 mm thick neodymium, one pole facing the sensor; nominal 3 mm air gap |
| 11 | **M4 fasteners** | Structural connections |
| 12 | **Heat-set inserts** | Printed-part threaded interfaces |
| 13 | **Pulley attachment hardware** | Screws, clamping hub, or other selected retention method |
| 14 | **Cable-management hardware** | Guides, clips, strain relief, as needed |

##### C. Assembly-Level Features to Resolve

These are not necessarily separate part files, but they must be addressed in the final design:

| Design Issue | What Needs to Be Established |
| :--- | :--- |
| **Bearing arrangement** | Central radial location and peripheral support/retention load path |
| **Roller count** | Eight 608-2RS: four lower, four upper, at 90-degree spacing |
| **Roller axles** | 8 mm axles matching the bearing inner race, supported on both sides |
| **Raceway** | Geometry, contact surface, wear, and alignment |
| **Idler/tensioner** | Idler in a housing pocket for fine tension plus slotted motor mount for coarse adjustment; diameter, center coordinates, contact side, locking, three-pulley path, wrap, and slot range open |
| **Mechanical hard stops** | Rotating-platform tab contacts a base post at each limit; 10-degree excluded zone opposite home; software limits inboard; strength open |
| **Hall/MT6701 gaps** | Hall reference magnet nominal 3 mm gap; MT6701 nominal 1 mm gap; concentricity and tolerance control required |
| **Output pulley attachment** | How torque transfers into the rotating platform |
| **Arm interface** | Bolt pattern, dimensions, and load transfer |
| **Motor adjustment** | How belt tension is set and maintained |
| **Encoder alignment** | Magnet position, air gap, and concentricity |
| **Homing alignment** | Sensor and magnet position |
| **Cable routing** | How wires accommodate the intended rotation |
| **Structural validation** | Deflection, bearing reactions, fastener loads, and printed-part strength |

---

#### 3. Model Comparison

| Feature | Quick Model | Final Model |
| :--- | :--- | :--- |
| **Custom part files** | 8 | Up to 16 |
| **Purchased representations** | 3 | Up to 14 |
| **Main purpose** | Feedback on architecture | Complete mechanical design |
| **Detailed bearing supports** | No | Yes |
| **Raceway and axles** | No | Yes |
| **Encoder and homing** | Simplified | Integrated |
| **Cable management** | Not detailed | Included |
| **Engineering validation** | Not required yet | Required |

> The final part count is a working breakdown, not a requirement to create 29 separate files. Components can be combined when it makes mechanical and manufacturing sense.

---

#### 4. Immediate Modeling Sequence

Start with the quick model in the following order:

1. `J1_Base.ipt`
2. `J1_Rotating_Platform.ipt`
3. `J1_Output_Pulley.ipt`
4. `J1_Motor_Mount.ipt`
5. `J1_Motor_Pulley.ipt`
6. `J1_Belt.ipt`
7. `J1_Central_Bearing_Concept.ipt`
8. `J1_Peripheral_Roller_Concept.ipt`

Then add the motor, encoder, and Hall sensor representations in the assembly.

* **First part:** `J1_Base.ipt` — Model the stationary base envelope and establish the J1 axis at the origin. Use that origin consistently for every subsequent component.