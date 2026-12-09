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
| 7 | `J1_Peripheral_Roller_Concept.ipt` | Simplified representation of peripheral support rollers |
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
* No finalized belt tensioning mechanism.

> **Deliverable Note:** The screenshot should show an isometric view and ideally a top view.

---

#### 2. Final J1 CAD Model

* **Target:** December 11 submission
* **Scope:** Complete mechanical breakdown, including the components that the preliminary model deliberately omits.

##### A. Custom Structural Parts (Up to 16)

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

> Some of these may eventually be combined into one printed component. Keep them separate initially so their geometry and function are clear.

##### B. Purchased-Component Representations (Up to 12)

| # | Component | Design Information |
| :--- | :--- | :--- |
| 1 | **NEMA 17 motor** | `17HS19-2004S` |
| 2 | **6807-2RS bearing** | $35 \times 47 \times 7\text{ mm}$; central locating role is still to be validated |
| 3 | **Eight 608-2RS bearings** | $8 \times 22 \times 7\text{ mm}$; four lower support rollers and four upper retaining rollers |
| 4 | **HTD-3M timing belt** | 405 mm × 9 mm × 2.4 mm, 3 mm pitch, 135 teeth; rubber with reinforced nylon cords. Requested 4-pack is Buy Later. [Provided listing](https://www.amazon.com/HUANLING-420-3M-9-Timing-Length-Height/dp/B0GS9D1BWV/) identifies a 420-3M-9 variant; verify the 405 mm/135-tooth variation before ordering. |
| 5 | **MT6701 encoder PCB** | Output position measurement |
| 6 | **Encoder magnet** | Diametrically magnetized |
| 7 | **Hall sensor module** | Homing reference (note: bare 3-pin A3144 recommended over PCB module for compact bracket packaging) |
| 8 | **Homing magnet** | Rotating reference target |
| 9 | **M4 fasteners** | Structural connections |
| 10 | **Heat-set inserts** | Printed-part threaded interfaces |
| 11 | **Pulley attachment hardware** | Screws, clamping hub, or other selected retention method |
| 12 | **Cable-management hardware** | Guides, clips, strain relief, as needed |

##### C. Assembly-Level Features to Resolve

These are not necessarily separate part files, but they must be addressed in the final design:

| Design Issue | What Needs to Be Established |
| :--- | :--- |
| **Bearing arrangement** | Central radial location and peripheral support/retention load path |
| **Roller count** | Number, angular spacing, and load distribution |
| **Roller axles** | Diameter, support method, bending strength, and retention |
| **Raceway** | Geometry, contact surface, wear, and alignment |
| **Mechanical hard stops** | Base-to-platform stop geometry at nominal −175° and +175°; strength, attachment, and software stopping margin |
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
| **Purchased representations** | 3 | Up to 13 |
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