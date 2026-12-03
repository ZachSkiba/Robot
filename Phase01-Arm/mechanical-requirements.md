## Phase 2 — Calculate the Arm's Mechanical Requirements

**Objective:** Determine the loads that the joints and motors must handle for both static and dynamic conditions.

---

### Step 4. Calculate Link and Payload Loads

Estimate weight, center of mass, moment of inertia, and moment-arm distance from each joint axis. Because Autodesk Inventor geometry is not yet complete, the static gravity model below is a simplified first-pass estimate rather than a final load calculation.

#### 4.1 Preliminary Geometry and Mass Assumptions

| Component | Preliminary Mass | Center of Mass from J2 |
| :--- | :--- | :--- |
| **Upper arm** | 0.50 kg | 100 mm |
| **J2 motor (NEMA 23)** | 1.68 kg | At J2 axis (0 mm) |
| **J3 motor (NEMA 23)** | 1.68 kg | 75 mm along the upper arm |
| **Forearm** | 0.40 kg | 287.5 mm |
| **J4 motor (NEMA 17)** | 0.390 kg | 375 mm |
| **J5 motor (NEMA 11)** | 0.115 kg | 400 mm |
| **J6 motor (NEMA 11)** | 0.115 kg | 425 mm |
| **Gripper** | 0.35 kg | 450 mm |
| **Payload** | 2.00 kg | 450 mm |

**Assumptions:**
* Upper arm length is 200 mm with center of mass at its midpoint (100 mm from shoulder).
* Forearm length is 175 mm with center of mass at its midpoint ($200 + 175/2 = 287.5\text{ mm}$ from shoulder).
* The 500 mm overall reach is measured from the J1 axis; the base-to-shoulder offset is 50 mm, leaving 450 mm from J2 to the tool center point.
* The J3 motor is mounted on the moving upper-arm/shoulder assembly, with its center of mass provisionally 75 mm from the J2 axis. It is not mounted on the stationary base and is not placed at the elbow.
* J2 is at 0 mm for the shoulder load calculation. J4–J6 motors, gripper, and payload use the listed estimated centers of mass.
* Arm is horizontal, so listed distances act as gravitational moment arms.
* The J1 NEMA 17 housing is fixed to the stationary base and is excluded from the moving-arm loads. Joint housings, transmission hardware, and cables are excluded until their masses and locations are established.

> **Mass Note:** Candidate listing masses now match the motor masses used in this model: 390 g for the NEMA 17, approximately 1.68 kg for the NEMA 23, and 115 g for the NEMA 11. Confirm the actual purchased models and revisions before treating these calculations as final design loads.

#### 4.2 Gravitational Torque at J2

For a horizontal arm, each component's gravitational torque contribution is:

$$T_i = m_i g r_i$$

Summing the estimated contributions:

| Component | Torque About J2 |
| :--- | :--- |
| **Upper arm** | 0.49 N·m |
| **J3 motor (75 mm from J2)** | 1.24 N·m |
| **Forearm** | 1.13 N·m |
| **J4 motor** | 1.43 N·m |
| **J5 motor** | 0.45 N·m |
| **J6 motor** | 0.48 N·m |
| **Gripper** | 1.55 N·m |
| **Payload** | 8.83 N·m |
| **Estimated total of modeled components** | **15.59 N·m** |

*Preliminary static estimate: the J2 motor is modeled on the J2 axis and contributes no gravity torque about that axis, but its mass still loads the shoulder structure and contributes to J1 inertia. Joint assemblies, cables, and belt forces are not included.*

#### 4.3 Gravitational Torque at J3

J3 supports the forearm and everything outboard of the elbow. Using the same assumptions:

| Component | Torque About J3 |
| :--- | :--- |
| **Forearm** | 0.34 N·m |
| **J4 motor** | 0.67 N·m |
| **J5 motor** | 0.23 N·m |
| **J6 motor** | 0.25 N·m |
| **Gripper** | 0.86 N·m |
| **Payload** | 4.91 N·m |
| **Estimated total of modeled downstream components** | **7.26 N·m** |

*The J3 NEMA 23 motor is upstream of the elbow, mounted on the moving upper-arm assembly. Its housing mass is therefore not a downstream J3 gravity or link-inertia load; its rotor inertia must be reflected through the remote belt drive when sizing J3 acceleration torque.*

#### 4.4 Implications for J1

J1 rotates about a vertical axis, so gravity does not produce the same direct rotational torque about J1 as it does about J2 and J3. However, the extended arm creates an overturning moment on the J1 bearing support and base. The payload alone contributes approximately:

$$M_{\text{payload}} = 2 \times 9.81 \times 0.5 = 9.81\text{ N}\cdot\text{m}$$

The full overturning load also includes links, motors, wrist, and gripper, depending on their heights and positions relative to the J1 bearing support.

#### Step 4 Preliminary Results

| Joint | Estimated Static Gravitational Torque |
| :--- | :--- |
| **J2 — Shoulder** | 15.59 N·m |
| **J3 — Elbow** | 7.26 N·m |
| **J1 — Base** | No direct gravity torque about vertical axis; evaluate overturning load |

* **Limitations & Outcome:** These are preliminary modeled-component loads, not validated motor-sizing values. The J3 motor location is assumed to be 75 mm from J2 and the actual hardware center of mass must be measured or taken from CAD. Joint assemblies, cables, belt forces, and exact motor masses remain unresolved. The 450 mm shoulder-to-tool distance follows the current 500 mm J1-axis reach and 50 mm shoulder offset.

---

### Step 5. Calculate Joint Rotational Inertia

**Objective:** Estimate the rotational inertia of the arm components about each joint axis to determine the additional torque required to accelerate and decelerate the robot.



#### 5.1 Governing Equations

* **Point mass:**
  $$J = m r^2$$
* **Uniform link rotating about one end:**
  $$J_{\text{link}} = \frac{1}{3} m L^2$$
* **Extended component with offset center of mass (parallel-axis theorem):**
  $$J = J_{\text{COM}} + m r_{\text{COM}}^2$$
* **Acceleration torque:**
  $$T_{\text{acceleration}} = J \alpha$$

where:
* $J$ = rotational inertia ($\text{kg}\cdot\text{m}^2$)
* $m$ = component mass ($\text{kg}$)
* $r$ = perpendicular distance from the joint axis to the component's center of mass ($\text{m}$)
* $\alpha$ = angular acceleration ($\text{rad/s}^2$)

*Note: Measure distance perpendicular to the rotation axis, not simply along the arm in every case.*



#### 5.2 Preliminary Geometry and Assumptions

| Component | Preliminary Mass | Center of Mass from J2 | Radial Distance from J1 at Full Extension |
| :--- | :--- | :--- | :--- |
| **Upper arm** | 0.50 kg | Uniform over 0–200 mm; COM at 100 mm | Uniform over 50–250 mm |
| **J2 motor (NEMA 23)** | 1.68 kg | At J2 axis (0 mm) | 50 mm |
| **J3 motor (NEMA 23)** | 1.68 kg | Assumed 75 mm along the upper arm | 125 mm |
| **Forearm** | 0.40 kg | Uniform over 200–375 mm; COM at 287.5 mm | COM at 337.5 mm |
| **J4 motor (NEMA 17)** | 0.390 kg | 375 mm | 425 mm |
| **J5 motor (NEMA 11)** | 0.115 kg | 400 mm | 450 mm |
| **J6 motor (NEMA 11)** | 0.115 kg | 425 mm | 475 mm |
| **Gripper** | 0.35 kg | 450 mm | 500 mm |
| **Payload** | 2.00 kg | 450 mm | 500 mm |

**Additional assumptions:**
* The J1-to-J2 shoulder offset is 50 mm. The upper arm and forearm are 200 mm and 175 mm long; the remaining J2-to-tool allowance is 75 mm.
* The J2 motor body is assumed to be carried by the J1 rotating assembly at a 50 mm radius from J1. Its COM is modeled on the J2 axis for J2 loads.
* The J3 motor body is carried by the moving upper-arm assembly. Its preliminary COM is 75 mm from J2, not at the J2 axis or at the J3 elbow.
* The J1 NEMA 17 motor body is fixed to the stationary base and is excluded from moving-arm inertia. Its rotor inertia is not included.
* Links are modeled as uniform members.
* Motors, gripper, and payload are modeled as point masses at the estimated centers of mass; motor-body centroidal inertia and rotor inertia are excluded. The candidate NEMA 11 rotor inertia is listed as $8.5 \times 10^{-7}\text{ kg}\cdot\text{m}^2$; its reflected contribution depends on the unselected transmission ratio. NEMA 17 rotor inertia is unverified, and NEMA 23 rotor-inertia data are inconsistent between references.
* Joint housings, transmission hardware, and cables from the mass budget are excluded from these load and inertia sums because their centers of mass are not established. The resulting calculations are lower-bound modeled-component estimates.
* Joint axes provisionally follow a conventional articulated arrangement: J1 vertical, J2 and J3 horizontal pitch axes, J4 wrist pitch, and J5/J6 wrist rotation axes approximately along the forearm/tool centerline.

> **Wrist-Axis Note:** Recalculate final J4–J6 values once actual joint-axis orientations and component geometry are established.


#### 5.3 Calculate Inertia About J2 — Shoulder

Uniform link rotating about one end for the upper arm:

$$J_{\text{upper arm}} = \frac{1}{3}(0.50)(0.20)^2 = 0.00667\text{ kg}\cdot\text{m}^2$$

Parallel-axis theorem for the forearm (center of mass at 287.5 mm from J2):

$$J_{\text{forearm}} = \frac{1}{12}(0.40)(0.175)^2 + (0.40)(0.2875)^2 = 0.03408\text{ kg}\cdot\text{m}^2$$

The relocated J3 motor is a point mass 75 mm from J2:

$$J_{\text{J3 motor}} = (1.68)(0.075)^2 = 0.00945\text{ kg}\cdot\text{m}^2$$

The J2 motor center is modeled on the J2 axis, so its body mass adds no point-mass inertia about J2. The remaining modeled components are treated as point masses:

$$J_{J2} = J_{\text{upper arm}} + J_{\text{forearm}} + J_{\text{J3 motor}} + \sum m_i r_i^2$$

| Component | Inertia About J2 ($\text{kg}\cdot\text{m}^2$) |
| :--- | ---: |
| Upper arm | 0.00667 |
| Forearm | 0.03408 |
| J3 motor at 75 mm | 0.00945 |
| J4 motor at 375 mm | 0.05484 |
| J5 motor at 400 mm | 0.01840 |
| J6 motor at 425 mm | 0.02077 |
| Gripper at 450 mm | 0.07088 |
| Payload at 450 mm | 0.40500 |
| **Total modeled inertia** | **0.62009** |

$$\boxed{J_{J2} \approx 0.620\text{ kg}\cdot\text{m}^2}$$



#### 5.4 Calculate Inertia About J3 — Elbow

Forearm rotating about its proximal end:

$$J_{\text{forearm}} = \frac{1}{3}(0.40)(0.175)^2 = 0.00408\text{ kg}\cdot\text{m}^2$$

Only components downstream of the elbow are included. The J3 motor body is mounted upstream on the upper arm and does not move with the forearm about J3; its rotor inertia must be reflected through the remote belt drive separately.

$$J_{J3} = \frac{1}{3} m_f L_f^2 + \sum m_i r_i^2$$

$$\boxed{J_{J3} \approx 0.173\text{ kg}\cdot\text{m}^2}$$



#### 5.5 Calculate Inertia About J1 — Base

For J1 (vertical rotation axis) with the arm extended radially outward from the base, the upper arm spans from $a = 0.05\text{ m}$ to $b = 0.25\text{ m}$ from J1. The J3 motor COM is at a 0.125 m J1 radius under the 75 mm J2 offset assumption.

$$J_{\text{upper arm, J1}} = \frac{m}{3}(a^2 + ab + b^2)$$

For the uniform forearm, whose center of mass is 0.3375 m from J1:

$$J_{\text{forearm, J1}} = \frac{1}{12}(0.40)(0.175)^2 + (0.40)(0.3375)^2 = 0.04658\text{ kg}\cdot\text{m}^2$$

The J2 motor, carried by the J1 rotating assembly, is modeled at a 0.05 m radius. The J1 motor housing is fixed to the stationary base and excluded. Other modeled components are point masses at the radial distances in Section 5.2:

$$J_{J1} = J_{\text{upper arm, J1}} + J_{\text{forearm, J1}} + \sum m_i r_i^2$$

| Component | Inertia About J1 ($\text{kg}\cdot\text{m}^2$) |
| :--- | ---: |
| Upper arm, uniform from 50 to 250 mm | 0.01292 |
| Forearm, including link inertia | 0.04658 |
| J2 motor at 50 mm | 0.00420 |
| J3 motor at 125 mm | 0.02625 |
| J4 motor at 425 mm | 0.07044 |
| J5 motor at 450 mm | 0.02329 |
| J6 motor at 475 mm | 0.02595 |
| Gripper at 500 mm | 0.08750 |
| Payload at 500 mm | 0.50000 |
| **Total modeled inertia** | **0.79713** |

$$\boxed{J_{J1} \approx 0.797\text{ kg}\cdot\text{m}^2}$$

*This is a body-mass estimate for the fully extended arm. It includes the J2 motor body but excludes the J1 motor body, rotor inertias, rotating platform, pulleys, cables, and other unmodeled mechanical components.*



#### 5.6 Estimate Inertia About J4 — Wrist Articulation

With J4 treated as a pitch axis perpendicular to the forearm, downstream components sit within the 75 mm wrist/tool allowance:

| Component | Mass | Distance from J4 |
| :--- | :--- | :--- |
| **J5 motor** | 0.115 kg | 25 mm |
| **J6 motor** | 0.115 kg | 50 mm |
| **Gripper** | 0.35 kg | 75 mm |
| **Payload** | 2.00 kg | 75 mm |

Treating these components as point masses:

$$J_{J4} = \sum m_i r_i^2$$

$$\boxed{J_{J4} \approx 0.01358\text{ kg}\cdot\text{m}^2}$$



#### 5.7 Estimate Inertia About J5 — Wrist Rotation

With J5 rotating approximately along the forearm centerline, inertia depends mainly on radial distribution around that axis:
* J6 motor COM: 30 mm from axis
* Gripper COM: 40 mm from axis
* Payload COM: 50 mm from axis

$$J_{J5} = \sum m_i r_i^2$$

$$\boxed{J_{J5} \approx 0.00566\text{ kg}\cdot\text{m}^2}$$



#### 5.8 Estimate Inertia About J6 — Tool Rotation

For J6 rotating end effector and payload about the tool axis (gripper COM at 40 mm, payload COM at 50 mm):

$$J_{J6} = m_g r_g^2 + m_p r_p^2$$

$$\boxed{J_{J6} \approx 0.00556\text{ kg}\cdot\text{m}^2}$$

*Wrist estimates are sensitive to actual gripper geometry and payload position—treat as preliminary packaging estimates rather than verified component properties.*



#### 5.9 Preliminary Rotational Inertia Results

Covers arm, downstream components, gripper, and payload; excludes motor rotor inertia and unmodeled rotating hardware.

| Joint | Estimated Inertia ($\text{kg}\cdot\text{m}^2$) |
| :--- | :--- |
| **J1 — Base** | 0.797 |
| **J2 — Shoulder** | 0.620 |
| **J3 — Elbow** | 0.173 |
| **J4 — Wrist articulation** | 0.01358 |
| **J5 — Wrist rotation** | 0.00566 |
| **J6 — Tool rotation** | 0.00556 |



#### 5.10 Calculate Preliminary Acceleration Torque

With the Phase 1 angular acceleration target of:

$$\alpha = 60^\circ/\text{s}^2 = 1.0472\text{ rad/s}^2$$

using $T = J\alpha$:

| Joint | Inertia ($\text{kg}\cdot\text{m}^2$) | Acceleration Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- |
| **J1** | 0.797 | 0.835 |
| **J2** | 0.620 | 0.649 |
| **J3** | 0.173 | 0.182 |
| **J4** | 0.01358 | 0.0142 |
| **J5** | 0.00566 | 0.0059 |
| **J6** | 0.00556 | 0.0058 |

*These are simplified inertial torque estimates, not total joint torque requirements. Include gravity, friction, transmission losses, and dynamic coupling between joints in Step 6.*

* **Step 5 Outcome & Limitations:** Preliminary rotational inertia estimates are established across all six joints, with J1 and J2 dominating due to moving most of the arm's mass, while wrist values depend heavily on wrist-axis orientation and geometry. These values omit motor rotor inertia (which must be added separately when accounting for belt reduction and motor torque), assume a straight extended arm rather than varying joint poses, and should be updated from Autodesk Inventor mass properties once geometry is built.

---

### Step 6. Calculate Required Torque for Each Joint

**Objective:** Estimate the output torque required at each joint by combining gravitational loading, acceleration, friction, transmission losses, and a design margin to evaluate motor and belt-reduction suitability.

> **Important Correction:** Earlier Step 4 and Step 5 calculations used slightly different geometry and component positions. The unified set of assumptions below supersedes those earlier torque estimates.



#### 6.1 Governing Equation

Preliminary output torque requirement per joint:

$$T_{\text{required}} = T_{\text{gravity}} + T_{\text{acceleration}} + T_{\text{friction}}$$

For conservative preliminary sizing, gravitational and acceleration torques are added in the direction producing the greatest load (in actual motion, they may oppose one another). A preliminary **1.5 design factor** is also applied to cover mass, geometry, and load uncertainty—not as a substitute for checking peak loads and fatigue.



#### 6.2 Assumptions Used

* **Payload:** 2 kg
* **Overall reach:** 500 mm from J1
* **Shoulder offset:** 50 mm from J1
* **Shoulder-to-tool distance:** ~450 mm
* **J3 motor:** NEMA 23 body carried by the moving upper arm, with preliminary COM 75 mm from J2
* **Angular acceleration:** $60^\circ/\text{s}^2 = 1.047\text{ rad/s}^2$
* **J2 and J3:** Evaluated with the arm horizontal
* **J4:** Evaluated with wrist assembly horizontal
* **J5 and J6:** Evaluated at the orientation giving the greatest gravitational moment from assumed off-axis masses
* **Friction allowance:** Provisional 10% of combined gravity and acceleration torque (bearing, belt, and seal friction are not yet characterized)
* **Transmission efficiency:** Handled separately when converting output torque into required motor torque



#### 6.3 Gravitational Torque

Using component masses and positions from Step 5:

| Joint | Estimated Gravitational Torque |
| :--- | :--- |
| **J1 — Base** | $0\text{ N}\cdot\text{m}$ about the vertical axis |
| **J2 — Shoulder** | $15.59\text{ N}\cdot\text{m}$ |
| **J3 — Elbow** | $7.26\text{ N}\cdot\text{m}$ |
| **J4 — Wrist articulation** | $1.81\text{ N}\cdot\text{m}$ |
| **J5 — Wrist rotation** | Up to $1.15\text{ N}\cdot\text{m}$ |
| **J6 — Tool rotation** | Up to $1.12\text{ N}\cdot\text{m}$ |

*J1 has no direct gravity torque about its vertical axis, but arm weight creates bearing loads and an overturning moment on the base. J4–J6 include only the modeled motor, gripper, and payload masses; joint-housing and cable allowances are omitted pending positions. J5 and J6 values are based on assumed wrist radial offsets and orientation.*



#### 6.4 Acceleration Torque

Using Step 5 inertia estimates and $T_{\text{acceleration}} = J\alpha$:

| Joint | Inertia ($\text{kg}\cdot\text{m}^2$) | Acceleration Torque |
| :--- | :--- | :--- |
| **J1** | 0.797 | $0.835\text{ N}\cdot\text{m}$ |
| **J2** | 0.620 | $0.649\text{ N}\cdot\text{m}$ |
| **J3** | 0.173 | $0.182\text{ N}\cdot\text{m}$ |
| **J4** | 0.01358 | $0.0142\text{ N}\cdot\text{m}$ |
| **J5** | 0.00566 | $0.0059\text{ N}\cdot\text{m}$ |
| **J6** | 0.00556 | $0.0058\text{ N}\cdot\text{m}$ |

*Assumes independent joint acceleration; a full dynamics model will also include inter-joint coupling.*



#### 6.5 Friction Allowance and Design Factor

With a preliminary 10% friction allowance:

$$T_{\text{with friction}} = 1.10\left(T_{\text{gravity}} + T_{\text{acceleration}}\right)$$

Applying the 1.5 design factor gives the preliminary output torque target:

$$T_{\text{design}} = 1.5\,T_{\text{with friction}}$$



#### 6.6 Preliminary Joint Torque Requirements

Output-side torque targets prior to applying belt reduction:

| Joint | Gravity ($\text{N}\cdot\text{m}$) | Acceleration ($\text{N}\cdot\text{m}$) | Design Torque ($\text{N}\cdot\text{m}$) |
| :--- | :--- | :--- | :--- |
| **J1 — Base** | 0 | 0.835 | 1.38 |
| **J2 — Shoulder** | 15.59 | 0.649 | 26.80 |
| **J3 — Elbow** | 7.26 | 0.182 | 12.27 |
| **J4 — Wrist articulation** | 1.81 | 0.0142 | 3.02 |
| **J5 — Wrist rotation** | 1.15 | 0.0059 | 1.91 |
| **J6 — Tool rotation** | 1.12 | 0.0058 | 1.85 |

*Conservative preliminary targets from simplified geometry and assumed masses; not yet verified motor-sizing specs.*



#### 6.7 Implications for Motor and Transmission Selection

Approximate motor torque for a belt reduction is:

$$T_{\text{motor}} = \frac{T_{\text{output}}}{R\eta}$$

where $R$ is reduction ratio and $\eta$ is transmission efficiency. The candidate models and supplied listing data are:

| Candidate motor | Holding torque | Rated current | Listing mass |
| :--- | ---: | ---: | ---: |
| STEPPERONLINE 17HS19-2004S (NEMA 17) | 0.59 N·m | 2.0 A/phase | 390 g |
| STEPPERONLINE 23HS45-4204S (NEMA 23) | 3.0 N·m | 4.2 A/phase | approximately 1.68 kg |
| YEJMKJ B0FHHSVXQ7 (NEMA 11) | 0.080 N·m | 0.8 A/phase | 115 g |

These are candidate listing values; confirm the actual inventory and exact revisions. The NEMA 11 listing specifies 8 N·cm (11.33 oz·in), not 33 oz·in. Its listed operating range of 0–600 RPM is not a torque-speed curve and does not guarantee usable torque throughout that range.

As a static screening calculation only, assuming 90% belt efficiency, the minimum reduction needed to meet each output target at the listed holding torque would be:

| Joint | Candidate motor holding torque | Minimum reduction at holding torque, assuming $\eta=0.90$ |
| :--- | ---: | ---: |
| J1 (NEMA 17) | 0.59 N·m | 2.6:1 |
| J2 (NEMA 23) | 3.0 N·m | 9.9:1 |
| J3 (NEMA 23) | 3.0 N·m | 4.5:1 |
| J4 (NEMA 17) | 0.59 N·m | 5.7:1 |
| J5 (NEMA 11) | 0.080 N·m | 26.5:1 |
| J6 (NEMA 11) | 0.080 N·m | 25.7:1 |

These are holding-torque-only lower bounds, not selected ratios or feasibility proof. At 60°/s joint speed (10 RPM output), the J5/J6 ratios imply about 265/257 RPM at the motor; the NEMA 11 has no available torque-speed curve to establish its torque there. This is a material reduction from the prior, incorrect 0.233 N·m assumption.

The supplied manufacturer-associated curve data are approximate and conditional (NEMA 17: OYOSTEPPER; NEMA 23: STEPPERONLINE). Verify the exact curve documents and test setup against the actual motor revisions:

| Motor and test conditions | Speed (RPM) | Torque (N·m) |
| :--- | ---: | ---: |
| NEMA 17, 24 V, 2 A/phase, half-step | 90 | 0.43 |
|  | 150 | 0.42 |
|  | 300 | 0.42 |
|  | 450 | 0.39 |
|  | 600 | 0.33 |
|  | 750 | 0.23 |
| NEMA 23, 36 V, 4.2 A/phase, half-step | 60 | 2.50 |
|  | 150 | 2.31 |
|  | 300 | 2.07 |
|  | 420 | 1.84 |

Illustrative comparison at 90% belt efficiency, using only the supplied curve points: J4 at 9:1 runs the NEMA 17 at 90 RPM and yields approximately 3.48 N·m at the output versus its 3.02 N·m target. J2 at 15:1 and J3 at 6:1 would yield approximately 31.2 N·m and 13.5 N·m under the NEMA 23 curve conditions, against 26.80 N·m and 12.27 N·m targets. These are not selected ratios, and the NEMA 23 results are not applicable to the currently listed 24 V supply without confirming or changing the power configuration. Driver current settings, exact curve documents, motor revisions, duty-cycle heating, tolerances, and operating margin remain unresolved; none of these examples establishes feasibility.

* **Step 6 Outcome & Limitations:** J2 is most demanding (26.80 N·m preliminary output target), followed by J3 (12.27 N·m). The corrected NEMA 11 candidate requires about 26:1 static reduction for J5/J6, but dynamic capacity cannot be assessed without its torque-speed curve. The NEMA 17/NEMA 23 curve points are conditional and do not validate the proposed drivers or supply. Final sizing still requires confirmed hardware/revisions, compatible drivers and supply, selected ratios and efficiencies, remaining rotor-inertia data, measured/CAD component centers of mass, and the missing joint housing, cable, and belt loads. Duty-cycle/thermal capacity and the 5 mm tool-deflection target also need validation.