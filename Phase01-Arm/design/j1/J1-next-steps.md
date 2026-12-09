# J1 Mechanical Design - Complete Project Workflow

* **Course:** MMAE 497 – Special Topics
* **Professor:** Ersin Das
* **Project:** Mechanical design and CAD development of J1 for a 6-DOF robotic arm

We should calculate the rest of the arm before finalizing J1's belt reduction, motor loading, and bearing arrangement. The reduction ratio must remain provisional until the arm's mass, reach, inertia, operating requirements, and selected motor torque-speed curve are known.

The important distinction is that we can establish a preliminary J1 architecture now, but its dimensions and transmission specifications should remain provisional until the system-level calculations are complete.

---

## Phase 1 - Establish the Complete Robot's Design Requirements

**Objective:** Establish what the entire robotic arm must do before sizing J1.

### Step 1. Define the Robot Configuration
Establish the intended configuration of all six joints:
* **J1:** Base rotation
* **J2:** Shoulder
* **J3:** Elbow
* **J4:** Wrist articulation
* **J5:** Wrist rotation
* **J6:** Tool / end-effector rotation

Determine the approximate link lengths, joint-axis orientations, and motor locations.

| Parameter | Preliminary Target |
| :--- | :--- |
| **Number of joints** | 6 |
| **Overall reach** | Approximately 500 mm |
| **Payload** | 2 kg |
| **J1 motor** | NEMA 17 |
| **J1 reduction** | Undetermined |
| **Joint transmission** | Belt-driven |
| **Construction** | Primarily 3D-printed components and metal hardware |

### Step 2. Establish the Arm's Mass Estimates
We need approximate masses for:
* Each structural link
* Each motor
* Each joint's belt transmission
* Each bearing and shaft
* The end effector
* The payload

Initially, estimates are acceptable. We can refine them as CAD develops.

> **Important:** Motor placement matters. A motor mounted near the base contributes less rotational inertia to the shoulder and elbow than the same motor mounted near the end of the arm.

### Step 3. Establish Operating Requirements
Define reasonable preliminary operating conditions:
* Maximum joint speed
* Desired acceleration
* Expected duty cycle
* Required positioning accuracy
* Maximum allowable deflection
* Expected operating configurations

We should not size a robot solely around static loads. Acceleration and deceleration can significantly increase joint torque requirements.

---

## Phase 2 - Calculate the Arm's Mechanical Requirements

**Objective:** Determine the loads that the joints and motors must handle.

### Step 4. Calculate Link and Payload Loads
For each link, estimate:
* Weight
* Center of mass
* Moment of inertia
* Distance from the relevant joint axis

For a horizontal arm configuration, calculate the gravitational torque at each joint. For example, the payload contribution at a horizontal shoulder joint is:

$$T_{\text{payload}} = m_{\text{payload}} g L$$

With a 2 kg payload at the preliminary 450 mm shoulder-to-tool distance:

$$T_{\text{payload}} = 2 \times 9.81 \times 0.45 = 8.83\text{ N}\cdot\text{m}$$

This is only the payload contribution. Link weights, motors, and other components also contribute.

### Step 5. Calculate Joint Rotational Inertia
Determine the equivalent rotational inertia seen by each joint. For a point mass:

$$J = m r^2$$

For an extended link, include its own mass moment of inertia and the parallel-axis contribution. We need this because the torque required to accelerate a joint is:

$$T_{\text{acceleration}} = J \alpha$$

where $\alpha$ is angular acceleration.

### Step 6. Calculate Required Torque for Each Joint
For each joint, consider:
1. Gravitational torque
2. Acceleration torque
3. Friction and transmission losses
4. Additional design margin

The general relationship is:

$$T_{\text{required}} = T_{\text{gravity}} + T_{\text{acceleration}} + T_{\text{friction}}$$

The actual torque calculation must account for the direction of gravity and joint motion. For J1, which rotates around a vertical axis, gravity generally does not produce the same direct joint torque as it does at a horizontal shoulder axis.

* **Deliverable:** A preliminary joint load and torque table for J1–J6.

---

## Phase 3 - Determine the Motor and Transmission Requirements

**Objective:** Establish whether the available motors can meet the calculated requirements.

### Step 7. Evaluate the Available Motors
For each motor, collect:
* Holding torque
* Torque-speed curve
* Rated current
* Supply voltage
* Rotor inertia
* Maximum practical operating speed
* Physical dimensions and mass

The preliminary allocation assigns a STEPPERONLINE 17HS19-2004S candidate to J1 (2.0 A/phase, 0.59 N·m listed holding torque, 390 g). Confirm that this is the actual motor on hand and that the 24 V, 2 A/phase curve applies with the selected driver. Candidate NEMA 23 motors are assigned to J2 and J3; their 36 V torque-speed curve does not establish performance with the currently listed 24 V supply. Verify motor identity, driver compatibility, and operating torque before selecting reductions.

### Step 8. Calculate the Reduction Ratio for Each Joint
For a belt-driven joint, the ideal relationship is:

$$T_{\text{output}} = T_{\text{motor}} R$$

Including transmission efficiency:

$$T_{\text{output}} = T_{\text{motor}} R \eta$$

where:
* $R$ = reduction ratio
* $\eta$ = transmission efficiency

The speed relationship is:

$$\omega_{\text{output}} = \frac{\omega_{\text{motor}}}{R}$$

We must evaluate both torque and speed. A larger reduction increases available output torque but decreases output speed.

### Step 9. Evaluate Motor Placement and Reflected Inertia
This is especially important for the complete arm. Compare:
* Motors mounted directly at their joints
* Motors mounted closer to the base
* Remote belt transmission to the joints

Moving motors closer to the base can reduce the inertia of the moving links, but remote transmissions introduce additional mechanical complexity.

* **Deliverable:** A preliminary motor and reduction-ratio selection for the complete arm.

At the end of this phase, we should have a defensible starting point for J1's reduction ratio.

---

## Phase 4 - Develop the J1 Mechanical Design

**Objective:** Convert the calculated mechanical requirements into an actual mechanical assembly.

### Step 10. Establish the J1 Design Envelope
Define:
* Maximum allowable base diameter
* Maximum assembly height
* Motor location
* Output shaft location
* Arm mounting interface
* Available space for the belt and pulleys
* Encoder mounting space
* Cable routing requirements

These dimensions should be based on the complete robot layout rather than selected independently.

### Step 11. Design the Output Shaft and Bearing Arrangement
Calculate and select:
* Output shaft diameter
* Bearing type and dimensions
* Bearing spacing
* Shaft retention
* Bearing housing dimensions
* Required fits and tolerances

The design must handle the radial loads, axial loads, and overturning moments generated by the arm. I would investigate a pair of spaced bearings supporting the output shaft rather than assuming a single bearing is sufficient.

### Step 12. Design the Belt Transmission
Once the reduction ratio is established, select:
* Belt profile
* Belt width
* Motor pulley tooth count
* Output pulley tooth count
* Belt length
* Center distance
* Tensioning mechanism

Select the belt profile and dimensions only after calculating transmitted loads and checking manufacturer ratings; do not purchase a belt or finalize pulley dimensions before then.

### Step 13. Design the Motor Mounting System
The preliminary arrangement is:
* NEMA 17 mounting orientation to be determined from the selected motor and packaging
* Motor shaft pointing downward
* Small pulley attached to the motor shaft
* Motor attached to a rigid, adjustable mounting bracket

The bracket must allow belt installation and tension adjustment without compromising motor alignment.

### Step 14. Design the Encoder Mounting System
Use the MT6701 as the preliminary encoder choice:
* Magnet attached to the J1 output shaft
* Sensor PCB mounted to the stationary housing
* Encoder positioned coaxially with the output shaft

This measures actual joint output position rather than only motor rotation. Provide mounting provisions for the separate Hall home sensor and reference magnet, and add independent mechanical hard stops for 350° total travel (nominally −175° to +175°). J1 homing uses the Hall reference, not a mechanical switch; set software limits inboard of the hard stops.

### Step 15. Design the Structural Components
Develop the CAD geometry for:
* Base plate
* Bearing housing
* Motor bracket
* Shaft support
* Arm mounting flange
* Encoder bracket
* Belt guards, if necessary

Use the available printing materials appropriately:
* **PC:** Candidate for functional pulleys and tough structural parts
* **PET-CF:** Candidate for stiff brackets and housings
* **PETG:** Useful for prototypes and less heavily loaded components
* **PLA / PLA-CF:** Primarily for fit checks and early prototypes

Critical bearing interfaces and highly loaded connections should not rely on weak printed threads or unsupported plastic.

---

## Phase 5 - CAD Assembly and Mechanical Validation

**Objective:** Verify that the assembly works geometrically and structurally.

### Step 16. Complete the J1 CAD Assembly
Assemble all components in Autodesk Inventor or SolidWorks. The assembly should show:
* Complete shaft and bearing arrangement
* Motor and mounting bracket
* Belt and pulley arrangement
* Encoder and magnet
* Structural housing
* Arm mounting interface
* Fasteners and mounting holes

### Step 17. Check Clearances and Assembly Access
Check:
* Belt clearance
* Pulley alignment
* Motor body clearance
* Encoder air gap
* Fastener accessibility
* Cable routing
* Mechanical travel limits
* Interference throughout the full rotation range

### Step 18. Perform Mechanical Calculations and Validation
Document the relevant engineering checks:

| Component | Required Validation |
| :--- | :--- |
| **Output shaft** | Bending, torsion, deflection |
| **Bearings** | Radial/axial loads and moment support |
| **Belt** | Torque capacity, tension, speed |
| **Pulleys** | Tooth loading and shaft attachment |
| **Motor bracket** | Stiffness and fastener loading |
| **Housing** | Structural stiffness and bearing retention |
| **Encoder** | Alignment, air gap, mounting stability |
| **Base interface** | Fastener loading and mounting stiffness |

Use CAD interference checks and appropriate stress/deflection analysis where useful.

### Step 19. Review Unresolved Design Decisions
Before releasing the design, document any remaining assumptions or limitations. For example:
* Whether cable routing, hard-stop strength, and stopping margins are adequate throughout the specified 350° travel
* Whether the selected belt has sufficient torque capacity
* Whether printed pulleys are suitable or should be replaced with aluminum
* Whether the wood mounting fixture is adequate for the planned prototype testing

---

## Phase 6 - Finalize the MMAE 497 Design Report

**Objective:** Present a concise engineering design report showing the design process and justification.

| Section | Content |
| :--- | :--- |
| **1. Abstract** | Design objective, approach, and final outcome |
| **2. Introduction** | Robot overview and J1's role |
| **3. Design Requirements** | Reach, payload, motor, travel, and constraints |
| **4. Mechanical Analysis** | Arm loads, torque, inertia, reduction selection |
| **5. J1 Mechanical Design** | Shaft, bearings, belt, motor mount, structure, encoder |
| **6. CAD Assembly** | Final assembly views, dimensions, interfaces |
| **7. Design Validation** | Calculations, clearances, structural checks, limitations |
| **8. Conclusion** | Final design decisions and remaining development |

Include the important equations and calculations, but avoid turning the report into a full derivation of every component. The CAD assembly should carry much of the explanation. Use:
* An overall isometric assembly view
* An exploded view
* A cross-sectional view showing the shaft, bearings, and belt arrangement
* Detail views of the motor mount and encoder