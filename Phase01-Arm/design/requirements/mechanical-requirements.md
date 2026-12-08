## Phase 2 — Calculate the Arm's Mechanical Requirements

**Objective:** Determine the loads that the joints and motors must handle under static and dynamic operating conditions. These calculations establish preliminary torque, inertia, and transmission requirements before detailed joint CAD is finalized.

> **Important:** This is a first-pass mechanical model. Component masses and locations are estimates until the robot is modeled in Autodesk Inventor. Assumptions are identified explicitly, particularly for J5 and J6, where the actual wrist-axis geometry has a major effect on the calculated loads.

---

### Step 4. Calculate Link and Payload Loads

**Objective:** Estimate gravitational loads, centers of mass, and moment arms for the arm components.

#### 4.1 Preliminary Geometry and Mass Assumptions

The robot has six positioning joints and a separate gripper actuator, for a total of seven motors.

| Component | Preliminary Mass | Center of Mass from J2 |
| :--- | :--- | :--- |
| **Upper arm** | 0.50 kg | 100 mm |
| **J2 motor (NEMA 23)** | 1.68 kg | At J2 axis |
| **J3 motor (NEMA 23)** | 1.68 kg | 75 mm |
| **Forearm** | 0.40 kg | 287.5 mm |
| **J4 motor (NEMA 17)** | 0.390 kg | 375 mm |
| **J5 motor (NEMA 17)** | 0.390 kg | 400 mm |
| **J6 motor (NEMA 11)** | 0.115 kg | 425 mm |
| **Gripper mechanism** | 0.350 kg | 450 mm |
| **Gripper actuator (NEMA 11)** | 0.115 kg | 450 mm |
| **Payload** | 2.00 kg | 450 mm |

**Geometry assumptions:**
* Upper arm length: 200 mm, with its center of mass at 100 mm from J2.
* Forearm length: 175 mm, with its center of mass at 287.5 mm from J2.
* J1-to-J2 shoulder offset: 50 mm.
* J2-to-tool-center-point distance: approximately 450 mm.
* Overall reach from J1 to the tool center point: approximately 500 mm.
* J3 motor is carried by the moving upper-arm assembly, with its center of mass provisionally 75 mm from J2.
* J2 motor is centered on the J2 axis for J2 torque calculations.
* J4, J5, J6, gripper, gripper actuator, and payload locations are preliminary estimates.
* The arm is horizontal for maximum modeled gravity loading at J2 and J3.
* Joint housings, bearings, pulleys, belts, fasteners, and cables are excluded until their masses and locations are established.

**Wrist-axis assumptions:**
* **J4 — Wrist pitch:** The axis is perpendicular to the forearm. The downstream wrist assembly is extended so gravity produces its maximum moment.
* **J5 — Wrist yaw:** The axis is nonparallel to J4. For conservative sizing, the J6 motor is assumed to be 25 mm from the J5 axis, while the gripper assembly and payload are assumed to have a 75 mm perpendicular moment arm.
* **J6 — Tool roll:** The axis runs approximately along the tool centerline. The gripper mechanism, gripper actuator, and payload should be approximately centered on this axis. A 25 mm effective radial offset is assumed to account for imperfect alignment and an off-center mass distribution.

The 25 mm J6 offset is a conservative preliminary packaging assumption, not a verified CAD dimension. It is more realistic than assuming the entire 2.465 kg downstream assembly is 75 mm away from the roll axis. A sensitivity check using a 35 mm offset is included later.

#### 4.2 Gravitational Torque at J2 — Shoulder

For a horizontal arm, the gravitational torque contribution from each component is:

$$T_i = m_i g r_i$$

where $r_i$ is the perpendicular distance from the J2 axis to the component's center of mass.

| Component | Calculation | Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- |
| **Upper arm** | $0.50(9.81)(0.100)$ | 0.491 |
| **J3 motor** | $1.68(9.81)(0.075)$ | 1.236 |
| **Forearm** | $0.40(9.81)(0.2875)$ | 1.128 |
| **J4 motor** | $0.390(9.81)(0.375)$ | 1.435 |
| **J5 motor** | $0.390(9.81)(0.400)$ | 1.530 |
| **J6 motor** | $0.115(9.81)(0.425)$ | 0.480 |
| **Gripper mechanism** | $0.350(9.81)(0.450)$ | 1.545 |
| **Gripper actuator** | $0.115(9.81)(0.450)$ | 0.508 |
| **Payload** | $2.00(9.81)(0.450)$ | 8.829 |
| **Total modeled torque** | | **17.181** |

The J2 motor is modeled directly on the J2 axis, so its center-of-mass contribution to gravitational torque about J2 is zero. Its mass still loads the shoulder structure and contributes to J1 inertia.

$$\boxed{T_{g,J2} = 17.18\text{ N}\cdot\text{m}}$$

#### 4.3 Gravitational Torque at J3 — Elbow

J3 supports the forearm and all components downstream of the elbow. The J3 motor body is mounted upstream on the moving upper-arm assembly and is excluded from the downstream body-mass calculation.

Assumed distances from J3:
* Forearm center of mass: 87.5 mm
* J4 motor: 175 mm
* J5 motor: 200 mm
* J6 motor: 225 mm
* Gripper mechanism, gripper actuator, and payload: 250 mm

| Component | Calculation | Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- |
| **Forearm** | $0.40(9.81)(0.0875)$ | 0.343 |
| **J4 motor** | $0.390(9.81)(0.175)$ | 0.670 |
| **J5 motor** | $0.390(9.81)(0.200)$ | 0.765 |
| **J6 motor** | $0.115(9.81)(0.225)$ | 0.254 |
| **Gripper mechanism** | $0.350(9.81)(0.250)$ | 0.858 |
| **Gripper actuator** | $0.115(9.81)(0.250)$ | 0.282 |
| **Payload** | $2.00(9.81)(0.250)$ | 4.905 |
| **Total modeled torque** | | **8.077** |

$$\boxed{T_{g,J3} = 8.08\text{ N}\cdot\text{m}}$$

The J3 motor's rotor inertia must still be included when sizing the remote belt transmission. Excluding its housing from the downstream body-mass model does not mean its rotor has no effect on J3 dynamics.

#### 4.4 Gravitational Torque at J4 — Wrist Pitch

For a conservative J4 estimate, assume the wrist-pitch axis is perpendicular to the forearm and the downstream components are extended along the 75 mm wrist/tool allowance.

| Component | Mass | Distance from J4 |
| :--- | :--- | :--- |
| **J5 motor (NEMA 17)** | 0.390 kg | 25 mm |
| **J6 motor (NEMA 11)** | 0.115 kg | 50 mm |
| **Gripper mechanism** | 0.350 kg | 75 mm |
| **Gripper actuator (NEMA 11)** | 0.115 kg | 75 mm |
| **Payload** | 2.00 kg | 75 mm |

$$T_{g,J4} = g \sum_i m_i r_i$$

$$T_{g,J4} = 9.81\left[(0.390)(0.025) + (0.115)(0.050) + (0.350 + 0.115 + 2.00)(0.075)\right]$$

$$\boxed{T_{g,J4} = 1.966\text{ N}\cdot\text{m}}$$

This represents the maximum modeled gravity moment when the wrist is oriented so gravity acts perpendicular to the component moment arms.

#### 4.5 Gravitational Torque at J5 — Wrist Yaw

J5 is the wrist-yaw axis and is nonparallel to J4. Its gravitational torque depends on its orientation relative to gravity and the perpendicular positions of the downstream components.

For a conservative preliminary estimate, assume:
* J5 axis is horizontal.
* J6 motor center of mass is 25 mm from J5.
* Gripper mechanism, gripper actuator, and payload centers of mass are 75 mm from J5.
* Gravity acts perpendicular to these moment arms.

| Component | Mass | Assumed Moment Arm |
| :--- | :--- | :--- |
| **J6 motor** | 0.115 kg | 25 mm |
| **Gripper mechanism** | 0.350 kg | 75 mm |
| **Gripper actuator** | 0.115 kg | 75 mm |
| **Payload** | 2.00 kg | 75 mm |

$$T_{g,J5} = 9.81\left[(0.115)(0.025) + (0.350 + 0.115 + 2.00)(0.075)\right]$$

$$\boxed{T_{g,J5} = 1.842\text{ N}\cdot\text{m}}$$

This is a conservative assumed gravity load. If the actual J5 axis is vertical, or the downstream components are closer to the axis, the actual gravity torque will be lower.

#### 4.6 Gravitational Torque at J6 — Tool Roll

J6 rotates the tool about its longitudinal axis. This is fundamentally different from a pitch or yaw joint.

If the gripper and payload are perfectly centered on the J6 roll axis, gravity produces essentially zero torque about J6, regardless of their total mass. Gravity acts downward, but the resulting force does not create a moment around the longitudinal roll axis when the center of mass lies on that axis.

The torque comes from radial mass eccentricity: the perpendicular distance between the center of mass and the J6 rotation axis. For a realistic conservative preliminary estimate, assume the combined downstream mass has an effective radial offset of 25 mm.

| Component | Mass | Assumed Effective Radial Offset |
| :--- | :--- | :--- |
| **Gripper mechanism** | 0.350 kg | 25 mm |
| **Gripper actuator** | 0.115 kg | 25 mm |
| **Payload** | 2.00 kg | 25 mm |
| **Combined downstream mass** | **2.465 kg** | **25 mm** |

$$T_{g,J6} = g \sum_i m_i r_i$$

$$T_{g,J6} = 9.81(0.350 + 0.115 + 2.00)(0.025)$$

$$\boxed{T_{g,J6} = 0.605\text{ N}\cdot\text{m}}$$

This is a conservative preliminary estimate based on a 25 mm effective radial offset. It does not assume the entire gripper and payload are 25 mm from the axis individually; it uses 25 mm as an effective center-of-mass offset for the combined downstream assembly.

The actual torque may be lower if the gripper and payload are better centered. It may be higher if the wrist packaging forces a larger radial offset.

> **J6 Geometry Requirement:** The wrist should be designed so the gripper and typical payload center of mass remain as close as practical to the roll axis. This is a mechanical design requirement, not merely a motor-sizing adjustment.

#### 4.7 Implications for J1 — Base

J1 rotates about a vertical axis. Gravity does not directly produce rotational torque about this axis, but the extended arm creates an overturning moment on the J1 bearing support and base.

For the 2 kg payload alone:

$$M_{\text{payload}} = m g r$$

$$M_{\text{payload}} = 2(9.81)(0.500)$$

$$\boxed{M_{\text{payload}} = 9.81\text{ N}\cdot\text{m}}$$

The complete modeled overturning moment includes the links and moving components using their radial distances from J1.

| Component | Mass | Radius from J1 |
| :--- | :--- | :--- |
| **Upper arm** | 0.50 kg | 150 mm |
| **J2 motor** | 1.68 kg | 50 mm |
| **J3 motor** | 1.68 kg | 125 mm |
| **Forearm** | 0.40 kg | 337.5 mm |
| **J4 motor** | 0.390 kg | 425 mm |
| **J5 motor** | 0.390 kg | 450 mm |
| **J6 motor** | 0.115 kg | 475 mm |
| **Gripper mechanism** | 0.350 kg | 500 mm |
| **Gripper actuator** | 0.115 kg | 500 mm |
| **Payload** | 2.00 kg | 500 mm |

$$M_{\text{overturning}} = g \sum_i m_i r_i$$

$$\boxed{M_{\text{overturning}} = 20.92\text{ N}\cdot\text{m}}$$

This is a simplified static overturning moment for the fully extended horizontal arm. Actual bearing reactions depend on bearing spacing, support geometry, and applied force locations.

#### Step 4 — Preliminary Results

| Joint | Estimated Static Gravitational Torque |
| :--- | :--- |
| **J1 — Base** | $0\text{ N}\cdot\text{m}$ about vertical axis |
| **J2 — Shoulder** | $17.18\text{ N}\cdot\text{m}$ |
| **J3 — Elbow** | $8.08\text{ N}\cdot\text{m}$ |
| **J4 — Wrist pitch** | $1.97\text{ N}\cdot\text{m}$ |
| **J5 — Wrist yaw** | $1.84\text{ N}\cdot\text{m}$ |
| **J6 — Tool roll** | $0.605\text{ N}\cdot\text{m}$ |

* **Step 4 Outcome and Limitations:** J2 and J3 carry the largest gravity loads because they support the extended arm and payload. J4 and J5 are modeled with conservative transverse-axis moment arms. J6 is treated as a roll axis, with a 25 mm effective radial eccentricity rather than an unrealistic 75 mm offset. Joint housings, transmission hardware, cables, and other unmodeled components remain excluded.

---

### Step 5. Calculate Joint Rotational Inertia

**Objective:** Estimate the rotational inertia of the arm components about each joint axis to determine the additional torque required to accelerate and decelerate the robot.

#### 5.1 Governing Equations

* **Point mass:**
  $$J = m r^2$$
* **Uniform link rotating about one end:**
  $$J_{\text{link}} = \frac{1}{3} m L^2$$
* **Extended component with offset center of mass:**
  $$J = J_{\text{COM}} + m r_{\text{COM}}^2$$
* **Acceleration torque:**
  $$T_{\text{acceleration}} = J \alpha$$

where:
* $J$ = rotational inertia ($\text{kg}\cdot\text{m}^2$)
* $m$ = component mass ($\text{kg}$)
* $r$ = perpendicular distance from the joint axis to the center of mass ($\text{m}$)
* $\alpha$ = angular acceleration ($\text{rad/s}^2$)

For J5 and J6, distances must be measured perpendicular to the actual rotation axes. Distance along the forearm is not automatically the correct radius.

#### 5.2 Preliminary Geometry and Assumptions

The current motor allocation is:

| Joint | Motor |
| :--- | :--- |
| **J1** | NEMA 17 |
| **J2** | NEMA 23 |
| **J3** | NEMA 23 |
| **J4** | NEMA 17 |
| **J5** | NEMA 17 |
| **J6** | NEMA 11 |
| **Separate gripper actuator** | NEMA 11 |

Links are modeled as uniform members. Motors, gripper, and payload are modeled as point masses at their estimated centers of mass.

**Additional assumptions:**
* J1-to-J2 shoulder offset is 50 mm.
* Upper arm and forearm lengths are 200 mm and 175 mm.
* J3 motor center of mass is 75 mm from J2.
* J2 motor body is carried by the J1 rotating assembly at a 50 mm radius from J1.
* J1 motor housing is fixed to the stationary base and excluded from moving-arm inertia.
* J3 motor body is upstream of J3 and excluded from downstream J3 body inertia.
* J4 and J5 use the conservative preliminary wrist assumptions from Step 4.
* J6 uses a 25 mm effective radial mass offset for the gripper mechanism, gripper actuator, and payload.
* Joint housings, transmission hardware, cables, and fasteners are excluded because their masses and locations have not yet been established.
* Motor-body centroidal inertia and rotor inertia are excluded and must be added separately during final transmission sizing.

#### 5.3 Calculate Inertia About J2 — Shoulder

The upper arm is a uniform 200 mm link rotating about one end:

$$J_{\text{upper arm}} = \frac{1}{3}(0.50)(0.20)^2 = 0.00667\text{ kg}\cdot\text{m}^2$$

The forearm is modeled using the parallel-axis theorem:

$$J_{\text{forearm}} = \frac{1}{12}(0.40)(0.175)^2 + (0.40)(0.2875)^2 = 0.03408\text{ kg}\cdot\text{m}^2$$

The J3 motor is a point mass 75 mm from J2:

$$J_{\text{J3 motor}} = (1.68)(0.075)^2 = 0.00945\text{ kg}\cdot\text{m}^2$$

| Component | Inertia About J2 ($\text{kg}\cdot\text{m}^2$) |
| :--- | :--- |
| **Upper arm** | 0.00667 |
| **Forearm** | 0.03408 |
| **J3 motor at 75 mm** | 0.00945 |
| **J4 motor at 375 mm** | 0.05484 |
| **J5 motor at 400 mm** | 0.06240 |
| **J6 motor at 425 mm** | 0.02077 |
| **Gripper mechanism at 450 mm** | 0.07088 |
| **Gripper actuator at 450 mm** | 0.02329 |
| **Payload at 450 mm** | 0.40500 |
| **Total modeled inertia** | **0.68738** |

The J2 motor is centered on the J2 axis and contributes no point-mass inertia about that axis.

$$\boxed{J_{J2} = 0.68738\text{ kg}\cdot\text{m}^2}$$

#### 5.4 Calculate Inertia About J3 — Elbow

Only components downstream of the elbow are included. The forearm rotates about its proximal end:

$$J_{\text{forearm}} = \frac{1}{3}(0.40)(0.175)^2 = 0.00408\text{ kg}\cdot\text{m}^2$$

| Component | Inertia About J3 ($\text{kg}\cdot\text{m}^2$) |
| :--- | :--- |
| **Forearm** | 0.00408 |
| **J4 motor at 175 mm** | 0.01194 |
| **J5 motor at 200 mm** | 0.01560 |
| **J6 motor at 225 mm** | 0.00582 |
| **Gripper mechanism at 250 mm** | 0.02188 |
| **Gripper actuator at 250 mm** | 0.00719 |
| **Payload at 250 mm** | 0.12500 |
| **Total modeled inertia** | **0.19151** |

The J3 motor body is upstream of the elbow and does not move with the forearm about J3. Its rotor inertia must be reflected through the remote belt transmission separately.

$$\boxed{J_{J3} = 0.19151\text{ kg}\cdot\text{m}^2}$$

#### 5.5 Calculate Inertia About J1 — Base

For J1, the arm rotates about a vertical axis with the arm extended radially outward. The upper arm spans from $a = 0.05\text{ m}$ to $b = 0.25\text{ m}$ from J1:

$$J_{\text{upper arm, J1}} = \frac{m}{3}(a^2 + ab + b^2)$$

$$J_{\text{upper arm, J1}} = \frac{0.50}{3}\left[(0.05)^2 + (0.05)(0.25) + (0.25)^2\right] = 0.01292\text{ kg}\cdot\text{m}^2$$

The forearm center of mass is 337.5 mm from J1:

$$J_{\text{forearm, J1}} = \frac{1}{12}(0.40)(0.175)^2 + (0.40)(0.3375)^2 = 0.04658\text{ kg}\cdot\text{m}^2$$

| Component | Inertia About J1 ($\text{kg}\cdot\text{m}^2$) |
| :--- | :--- |
| **Upper arm, uniform from 50 to 250 mm** | 0.01292 |
| **Forearm, including link inertia** | 0.04658 |
| **J2 motor at 50 mm** | 0.00420 |
| **J3 motor at 125 mm** | 0.02625 |
| **J4 motor at 425 mm** | 0.07044 |
| **J5 motor at 450 mm** | 0.07898 |
| **J6 motor at 475 mm** | 0.02595 |
| **Gripper mechanism at 500 mm** | 0.08750 |
| **Gripper actuator at 500 mm** | 0.02875 |
| **Payload at 500 mm** | 0.50000 |
| **Total modeled inertia** | **0.88157** |

The J1 motor housing is fixed to the stationary base and excluded.

$$\boxed{J_{J1} = 0.88157\text{ kg}\cdot\text{m}^2}$$

This is the body-mass inertia of the fully extended arm. It excludes the J1 motor rotor, rotating platform, transmission hardware, cables, and other unmodeled components.

#### 5.6 Estimate Inertia About J4 — Wrist Pitch

Assume the J4 axis is perpendicular to the forearm and the downstream components are distributed along the 75 mm wrist/tool allowance.

| Component | Mass | Distance from J4 |
| :--- | :--- | :--- |
| **J5 motor** | 0.390 kg | 25 mm |
| **J6 motor** | 0.115 kg | 50 mm |
| **Gripper mechanism** | 0.350 kg | 75 mm |
| **Gripper actuator** | 0.115 kg | 75 mm |
| **Payload** | 2.00 kg | 75 mm |

$$J_{J4} = \sum_i m_i r_i^2$$

$$J_{J4} = (0.390)(0.025)^2 + (0.115)(0.050)^2 + (0.350 + 0.115 + 2.00)(0.075)^2$$

$$\boxed{J_{J4} = 0.01440\text{ kg}\cdot\text{m}^2}$$

The J4 motor body is centered on its own output axis and is not included as a downstream point mass. Its rotor inertia must be included separately.

#### 5.7 Estimate Inertia About J5 — Wrist Yaw

For a conservative J5 estimate, use the same downstream geometry established for the J5 gravity calculation:
* **J6 motor center of mass:** 25 mm from J5.
* **Gripper mechanism:** 75 mm from J5.
* **Gripper actuator:** 75 mm from J5.
* **Payload:** 75 mm from J5.

The J5 motor itself is centered on its own axis and is excluded from the downstream point-mass inertia.

$$J_{J5} = \sum_i m_i r_i^2$$

$$J_{J5} = (0.115)(0.025)^2 + (0.350 + 0.115 + 2.00)(0.075)^2$$

$$\boxed{J_{J5} = 0.01394\text{ kg}\cdot\text{m}^2}$$

This is a conservative estimate assuming the listed distances are perpendicular to the J5 axis. The final value must be recalculated from the actual wrist geometry.

#### 5.8 Estimate Inertia About J6 — Tool Roll

J6 rotates the gripper and payload about the tool's longitudinal axis. The correct inertia calculation uses the radial distance from that axis, not the distance along the forearm or wrist. For a realistic conservative estimate, assume the combined downstream mass has an effective radial offset of 25 mm.

$$J_{J6} = \sum_i m_i r_i^2$$

$$J_{J6} = (0.350 + 0.115 + 2.00)(0.025)^2$$

$$\boxed{J_{J6} = 0.001541\text{ kg}\cdot\text{m}^2}$$

The J6 motor body is centered on its own axis and is excluded from this downstream inertia. Its rotor inertia must be included separately.

This result is substantially lower than the previous $0.01387\text{ kg}\cdot\text{m}^2$ estimate because the previous calculation assumed a 75 mm radial offset. For a tool-roll joint, that would represent a very eccentric wrist assembly rather than a normally centered design.

#### 5.9 J6 Offset Sensitivity Check

Because the J6 inertia depends strongly on the radial distribution of mass, it is useful to check how the result changes if the wrist is less well centered.

| Effective Radial Offset | J6 Inertia ($\text{kg}\cdot\text{m}^2$) | Gravity Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- |
| **15 mm** | 0.000555 | 0.363 |
| **25 mm — preliminary design assumption** | 0.001541 | 0.605 |
| **35 mm** | 0.003020 | 0.846 |
| **75 mm — previous assumption** | 0.013866 | 1.812 |

The 75 mm case is retained only as a comparison. It should not be the nominal J6 design assumption unless the CAD model actually places the combined center of mass that far from the roll axis.

> **Design Implication:** The wrist should aim for an effective radial center-of-mass offset of 25 mm or less. A 35 mm offset is a useful conservative packaging check. If Inventor shows a larger offset, the J6 torque and reduction must be recalculated.

#### 5.10 Preliminary Rotational Inertia Results

| Joint | Estimated Inertia ($\text{kg}\cdot\text{m}^2$) |
| :--- | :--- |
| **J1 — Base** | 0.88157 |
| **J2 — Shoulder** | 0.68738 |
| **J3 — Elbow** | 0.19151 |
| **J4 — Wrist pitch** | 0.01440 |
| **J5 — Wrist yaw** | 0.01394 |
| **J6 — Tool roll** | 0.001541 |

These values cover the modeled arm, downstream motors, gripper, gripper actuator, and payload. They exclude motor rotor inertia and unmodeled rotating hardware.

#### 5.11 Calculate Preliminary Acceleration Torque

The Phase 1 angular acceleration target is:

$$\alpha = 60^\circ/\text{s}^2 = 1.0472\text{ rad/s}^2$$

Using:

$$T_{\text{acceleration}} = J \alpha$$

| Joint | Inertia ($\text{kg}\cdot\text{m}^2$) | Acceleration Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- |
| **J1** | 0.88157 | 0.9232 |
| **J2** | 0.68738 | 0.7198 |
| **J3** | 0.19151 | 0.2006 |
| **J4** | 0.01440 | 0.0151 |
| **J5** | 0.01394 | 0.0146 |
| **J6** | 0.001541 | 0.00161 |

These are simplified inertial torque estimates. They do not include gravity, friction, transmission losses, motor rotor inertia, or dynamic coupling between joints.

* **Step 5 Outcome and Limitations:** J1 and J2 dominate because they accelerate most of the arm's mass. J5 has a relatively high downstream inertia because its assumed moment arms are larger. J6 has substantially lower inertia because its roll axis is approximately aligned with the tool centerline and its assumed effective radial offset is only 25 mm. Final values must be updated using Autodesk Inventor mass properties and actual axis geometry.

---

### Step 6. Calculate Required Torque for Each Joint

**Objective:** Estimate the output torque required at each joint by combining gravitational loading, acceleration, friction, and a design margin. These values will be used to screen motor and belt-reduction suitability.

#### 6.1 Governing Equation

The preliminary output torque requirement is:

$$T_{\text{required}} = T_{\text{gravity}} + T_{\text{acceleration}} + T_{\text{friction}}$$

For conservative preliminary sizing, gravitational and acceleration torques are added in the direction producing the greatest load. In actual motion, they may oppose one another.

A preliminary 1.5 design factor is applied to account for uncertainty in mass, geometry, and loading. This is not a substitute for checking peak loads, fatigue, or thermal capacity.

#### 6.2 Assumptions Used

* **Payload:** 2 kg.
* **Overall reach:** 500 mm from J1.
* **Shoulder offset:** 50 mm from J1.
* **Shoulder-to-tool distance:** Approximately 450 mm.
* **J3 motor:** NEMA 23 carried by the moving upper arm, with its center of mass 75 mm from J2.
* **Angular acceleration:** $1.0472\text{ rad/s}^2$.
* **J2 and J3:** Evaluated with the arm horizontal.
* **J4:** Evaluated with the wrist extended and horizontal.
* **J5:** Evaluated with a horizontal axis and maximum assumed gravity moment.
* **J6:** Evaluated with a 25 mm effective radial mass offset from the roll axis.
* **Friction allowance:** Provisional 10% of combined gravity and acceleration torque.
* **Belt transmission efficiency:** Handled separately when converting output torque into required motor torque.

The 10% friction allowance is an estimate for preliminary mechanical losses. It has not been established through bearing or transmission testing. Actual breakaway friction may differ from running friction.

#### 6.3 Gravitational Torque

Using the updated component masses and assumptions from Step 4:

| Joint | Estimated Gravitational Torque |
| :--- | :--- |
| **J1 — Base** | $0\text{ N}\cdot\text{m}$ about vertical axis |
| **J2 — Shoulder** | $17.181\text{ N}\cdot\text{m}$ |
| **J3 — Elbow** | $8.077\text{ N}\cdot\text{m}$ |
| **J4 — Wrist pitch** | $1.966\text{ N}\cdot\text{m}$ |
| **J5 — Wrist yaw** | $1.842\text{ N}\cdot\text{m}$ |
| **J6 — Tool roll** | $0.605\text{ N}\cdot\text{m}$ |

J1 has no direct gravity torque about its vertical rotation axis, but its bearing support must withstand the overturning moment calculated in Step 4.

J5 and J6 use different geometric assumptions. J5 is modeled as a transverse wrist axis with a 75 mm downstream moment arm. J6 is modeled as a longitudinal roll axis with a 25 mm effective radial eccentricity.

#### 6.4 Acceleration Torque

Using the Step 5 inertia estimates:

$$T_{\text{acceleration}} = J \alpha$$

| Joint | Inertia ($\text{kg}\cdot\text{m}^2$) | Acceleration Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- |
| **J1** | 0.88157 | 0.9232 |
| **J2** | 0.68738 | 0.7198 |
| **J3** | 0.19151 | 0.2006 |
| **J4** | 0.01440 | 0.0151 |
| **J5** | 0.01394 | 0.0146 |
| **J6** | 0.001541 | 0.00161 |

These values assume independent joint acceleration. A complete multibody dynamics model would also include inter-joint coupling.

#### 6.5 Friction Allowance and Design Factor

A preliminary 10% friction allowance is applied:

$$T_{\text{with friction}} = 1.10\left(T_{\text{gravity}} + T_{\text{acceleration}}\right)$$

Applying the 1.5 design factor:

$$T_{\text{design}} = 1.5\,T_{\text{with friction}}$$

Combining these:

$$\boxed{T_{\text{design}} = 1.65\left(T_{\text{gravity}} + T_{\text{acceleration}}\right)}$$

Belt efficiency is not included in this equation. It is applied separately when converting the output torque requirement into motor torque.

#### 6.6 Preliminary Joint Torque Requirements

The resulting output-side torque targets are:

| Joint | Gravity ($\text{N}\cdot\text{m}$) | Acceleration ($\text{N}\cdot\text{m}$) | Design Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- | :--- |
| **J1 — Base** | 0 | 0.9232 | 1.52 |
| **J2 — Shoulder** | 17.181 | 0.7198 | 29.54 |
| **J3 — Elbow** | 8.077 | 0.2006 | 13.66 |
| **J4 — Wrist pitch** | 1.966 | 0.0151 | 3.27 |
| **J5 — Wrist yaw** | 1.842 | 0.0146 | 3.06 |
| **J6 — Tool roll** | 0.605 | 0.00161 | 1.00 |

These are preliminary design targets at the joint outputs. They include the 10% friction allowance and 1.5 design factor, but exclude unmodeled mechanical masses and dynamic coupling.

**Separate gripper actuator:** The gripper NEMA 11 is not one of the six positioning joints. Its required torque must be calculated separately using the required finger force, finger travel, mechanism geometry, transmission ratio, and efficiency. The 2 kg payload does not independently establish the required finger force or actuator torque.

#### 6.7 J6 Reduction Sensitivity

The J6 output torque is sensitive to the effective radial offset of the downstream mass. The following table uses the same acceleration, friction allowance, and design factor as the rest of the arm.

| Effective Radial Offset | Gravity Torque ($\text{N}\cdot\text{m}$) | Acceleration Torque ($\text{N}\cdot\text{m}$) | J6 Design Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- | :--- |
| **15 mm** | 0.363 | 0.00058 | 0.60 |
| **25 mm — preliminary assumption** | 0.605 | 0.00161 | 1.00 |
| **35 mm** | 0.846 | 0.00316 | 1.40 |
| **75 mm — previous assumption** | 1.812 | 0.0145 | 3.01 |

The 25 mm case is the preliminary design point. The 35 mm case is a useful packaging stress test. The 75 mm case is not the expected design condition and should not be used unless the actual CAD geometry justifies it.

> **J6 Preliminary Design Requirement:** Design the wrist around approximately $1.00\text{ N}\cdot\text{m}$ of output torque, while checking that the final assembly does not exceed the 35 mm eccentricity case without recalculating the reduction.

#### 6.8 Implications for Motor and Transmission Selection

For a belt reduction:

$$T_{\text{motor}} = \frac{T_{\text{output}}}{R \eta}$$

where:
* $R$ is the reduction ratio.
* $\eta$ is transmission efficiency.
* $T_{\text{motor}}$ is required motor torque at the operating speed.
* $T_{\text{output}}$ is required torque at the joint output.

For preliminary screening, assume 90% belt transmission efficiency.

| Candidate Motor | Holding Torque | Rated Current | Listing Mass |
| :--- | :--- | :--- | :--- |
| **STEPPERONLINE 17HS19-2004S (NEMA 17)** | $0.59\text{ N}\cdot\text{m}$ | 2.0 A/phase | 0.390 kg |
| **STEPPERONLINE 23HS45-4204S (NEMA 23)** | $3.0\text{ N}\cdot\text{m}$ | 4.2 A/phase | Approximately 1.68 kg |
| **YEJMKJ NEMA 11** | $0.080\text{ N}\cdot\text{m}$ | 0.8 A/phase | 0.115 kg |

The NEMA 11 candidate's specified holding torque is $8\text{ N}\cdot\text{cm}$, or $0.080\text{ N}\cdot\text{m}$. Its listing's 0–600 RPM operating range is not a torque-speed curve and does not guarantee usable torque throughout that range.

##### Static Holding-Torque Screening

Assuming 90% belt efficiency, the minimum reduction based on holding torque alone is:

$$R_{\min} = \frac{T_{\text{design}}}{T_{\text{holding}} \eta}$$

| Joint | Candidate Motor | Holding Torque | Minimum Reduction from Holding Torque |
| :--- | :--- | :--- | :--- |
| **J1** | NEMA 17 | $0.59\text{ N}\cdot\text{m}$ | 2.9:1 |
| **J2** | NEMA 23 | $3.0\text{ N}\cdot\text{m}$ | 10.9:1 |
| **J3** | NEMA 23 | $3.0\text{ N}\cdot\text{m}$ | 5.1:1 |
| **J4** | NEMA 17 | $0.59\text{ N}\cdot\text{m}$ | 6.2:1 |
| **J5** | NEMA 17 | $0.59\text{ N}\cdot\text{m}$ | 5.8:1 |
| **J6** | NEMA 11 | $0.080\text{ N}\cdot\text{m}$ | 13.9:1 |

These are holding-torque-only lower bounds. They are not selected ratios and do not prove that the motors can provide the required torque while moving.

The corrected J6 result is approximately 13.9:1 rather than 41.9:1. The difference comes from correcting the assumed radial offset from 75 mm to 25 mm.

##### Preliminary J6 Reduction Recommendation

A 13.9:1 ratio is only the theoretical minimum based on stationary holding torque. It does not provide adequate evidence that the NEMA 11 can supply the required torque while rotating.

For the 25 mm eccentricity design case:

$$T_{\text{motor}} = \frac{1.00}{20(0.90)}$$

$$\boxed{T_{\text{motor}} \approx 0.0556\text{ N}\cdot\text{m}}$$

A 20:1 reduction is the preliminary J6 ratio to investigate. At the target output speed of 10 RPM, this would require approximately 200 RPM at the motor.

The required $0.0556\text{ N}\cdot\text{m}$ is below the NEMA 11's $0.080\text{ N}\cdot\text{m}$ holding torque, but that comparison alone is not sufficient. The motor must be able to deliver at least $0.0556\text{ N}\cdot\text{m}$ at approximately 200 RPM under the actual driver and supply conditions.

If the final effective eccentricity is closer to 35 mm, the design torque rises to approximately $1.40\text{ N}\cdot\text{m}$. At 20:1, the required motor torque would rise to approximately $0.0779\text{ N}\cdot\text{m}$, which is nearly the motor's stationary holding torque. In that case, the NEMA 11 may not be adequate dynamically.

Therefore:
* Keep the NEMA 11 as the initial J6 motor candidate.
* Use 20:1 as the preliminary reduction target for the 25 mm design case.
* Keep the effective radial mass offset at or below 25 mm if practical.
* Verify the motor's torque at approximately 200 RPM.
* If the 35 mm case must be supported, consider a larger motor or a different transmission arrangement rather than assuming the NEMA 11 will work.

A 20:1 ratio is a preliminary design direction, not a verified final selection.

##### Motor Speed at the Target Joint Speed

The target joint output speed is $60^\circ/\text{s}$, equivalent to 10 RPM.

$$n_{\text{motor}} = 10R$$

| Joint | Holding-Torque Screening Ratio | Motor Speed at $60^\circ/\text{s}$ Output |
| :--- | :--- | :--- |
| **J1** | 2.9:1 | 29 RPM |
| **J2** | 10.9:1 | 109 RPM |
| **J3** | 5.1:1 | 51 RPM |
| **J4** | 6.2:1 | 62 RPM |
| **J5** | 5.8:1 | 58 RPM |
| **J6** | 13.9:1 | 139 RPM |

For the preliminary 20:1 J6 ratio:

$$n_{\text{motor,J6}} = 10(20) = 200\text{ RPM}$$

The 200 RPM operating point must be used when checking the NEMA 11's available running torque.

##### Dynamic Motor Torque and Starting Conditions

Holding torque is the static torque available when the energized motor is stationary. Pull-out torque is the maximum torque the motor can sustain while running at a given speed, and it generally decreases as speed increases.

Pull-in torque limits the load that can be started or stopped without an acceleration ramp. A controlled acceleration ramp can improve starting capability, but it does not remove the need to verify the motor's dynamic torque.

Breakaway friction can exceed running friction in some mechanisms. This must be measured or estimated from the actual bearings and transmission rather than treated as a universal fixed percentage.

##### Motor Rotor Inertia

Motor rotor inertia must be included when selecting belt reductions. The motor rotor inertia reflected to the joint output is:

$$J_{\text{reflected}} = J_{\text{motor}} R^2$$

The corresponding motor torque required to accelerate the rotor is:

$$T_{\text{rotor,motor}} = J_{\text{motor}} R \alpha_{\text{joint}}$$

The NEMA 11 candidate has a listed rotor inertia of:

$$J_{\text{motor,NEMA11}} = 8.5 \times 10^{-7}\text{ kg}\cdot\text{m}^2$$

NEMA 17 rotor inertia still requires confirmation, and NEMA 23 rotor-inertia data are inconsistent between references. These values must be verified before final transmission sizing.

##### Available Torque-Speed Data

The approximate candidate torque-speed data previously identified are:

| Motor and Test Conditions | Speed (RPM) | Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- |
| **NEMA 17, 24 V, 2 A/phase, half-step** | 90 | 0.43 |
| **NEMA 17, 24 V, 2 A/phase, half-step** | 150 | 0.42 |
| **NEMA 17, 24 V, 2 A/phase, half-step** | 300 | 0.42 |
| **NEMA 17, 24 V, 2 A/phase, half-step** | 450 | 0.39 |
| **NEMA 17, 24 V, 2 A/phase, half-step** | 600 | 0.33 |
| **NEMA 17, 24 V, 2 A/phase, half-step** | 750 | 0.23 |
| **NEMA 23, 36 V, 4.2 A/phase, half-step** | 60 | 2.50 |
| **NEMA 23, 36 V, 4.2 A/phase, half-step** | 150 | 2.31 |
| **NEMA 23, 36 V, 4.2 A/phase, half-step** | 300 | 2.07 |
| **NEMA 23, 36 V, 4.2 A/phase, half-step** | 420 | 1.84 |

These are approximate manufacturer-associated curve values and must be confirmed against the exact motor revisions and test conditions.

The NEMA 17 curve is associated with a 24 V test condition, but its use still depends on the actual driver current, cooling, and operating conditions. The NEMA 23 curve was measured at 36 V and cannot be used as proof of performance with the current 24 V supply.

There is no verified NEMA 11 torque-speed curve available in this preliminary model. Therefore, the NEMA 11's ability to deliver the required torque at 200 RPM remains unverified.

##### Driver and Power Supply Limitations

The current hardware allocation is:
* Five TMC2209 modules for J1, J4, J5, J6, and the separate gripper actuator.
* Two Tofelf DM556 drivers for J2 and J3.
* One additional TMC2209 module remains available as a spare.
* Mean Well LRS-350-24 power supply: 24 V, 14.6 A, 350 W.

The TMC2209 modules are suitable candidates for the NEMA 11 motors. The NEMA 17 motors are near the modules' advertised current ceiling, so continuous current capability and thermal performance must be verified.

The Tofelf DM556 drivers must be checked against the NEMA 23 motor current requirements. The exact current-setting table and continuous-current capability should be confirmed for the user's DM556 model.

The 350 W supply has not yet been validated against the complete system. Motor phase current is not equal to DC supply current, so total supply demand must be estimated using the driver and motor operating conditions rather than simply adding the phase-current ratings.

#### Step 6 — Preliminary Results and Limitations

J2 is the most demanding calculated positioning joint, with a preliminary design output torque of approximately $29.54\text{ N}\cdot\text{m}$. J3 follows at $13.66\text{ N}\cdot\text{m}$.

The wrist design torque targets are approximately:
* **J4:** $3.27\text{ N}\cdot\text{m}$.
* **J5:** $3.06\text{ N}\cdot\text{m}$.
* **J6:** $1.00\text{ N}\cdot\text{m}$.

J5 retains a conservative transverse-axis gravity model with 75 mm downstream moment arms. J6 uses a more realistic 25 mm effective radial eccentricity for the tool-roll axis.

The J6 NEMA 11 is still a component that requires verification. Its holding-torque-only minimum reduction is approximately 13.9:1. A 20:1 reduction is the preliminary ratio to investigate, requiring approximately $0.0556\text{ N}\cdot\text{m}$ from the motor at 200 RPM for the 25 mm eccentricity design case.

This is a much more reasonable starting point than the previous 41.9:1 estimate. However, the motor's torque-speed performance must be confirmed before the NEMA 11 and 20:1 reduction can be approved.

**Final sizing requires:**
* Verified motor torque-speed data.
* Verified driver current capability.
* Supply compatibility.
* Motor rotor inertia.
* Actual belt efficiency.
* Updated Inventor mass properties.
* Masses of joint housings, transmission hardware, and cables.
* Actual wrist-axis locations and component center-of-mass offsets.
* A separate force-based calculation for the gripper actuator.

---

### Phase 2 — Overall Outcome

The preliminary mechanical load model reflects the current six-positioning-joint architecture and separate gripper actuator. It includes updated component masses, estimated centers of mass, gravitational torque, rotational inertia, acceleration torque, and preliminary output torque requirements.

The calculations identify J2 and J3 as the most demanding arm joints because they support and move the majority of the arm and payload mass.

The wrist calculations identify J4 and J5 as transverse joints that must support the downstream wrist and payload. J6 is treated correctly as a tool-roll axis: its torque depends primarily on radial mass eccentricity, not simply on the total payload mass or distance along the tool.

The preliminary J6 design uses a 25 mm effective radial offset, resulting in approximately 0.605 N·m of gravity torque and 1.00 N·m of design output torque. A 20:1 reduction is the initial candidate to investigate with the NEMA 11, subject to verification of running torque at approximately 200 RPM.

These results are preliminary design estimates, not final verified loads. The next step is to establish the wrist-axis arrangement and component placements in Autodesk Inventor, then update the mass properties, moment arms, and inertias. The resulting loads will be used to finalize belt reductions, motor loading, shaft design, bearing selection, and structural dimensions.