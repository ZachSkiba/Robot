### Step 7. Select Motors, Drivers, and Preliminary Transmission Ratios

**Objective:** Assign the available motors and drivers to all seven actuators and establish preliminary transmission ratios based on the Phase 2 torque requirements, realistic operating speeds, and available electrical components.

---

#### 7.1. Confirm Available Motor Inventory

The robot uses six positioning joints and one independent gripper actuator, requiring seven motors total.

| Motor | Model | Quantity | Key Specifications |
| :--- | :--- | ---: | :--- |
| **NEMA 23** | STEPPERONLINE 23HS45-4204S | 2 | $3.0\text{ N}\cdot\text{m}$ holding torque, $4.2\text{ A/phase}$, approximately $0.88$–$0.90\ \Omega$ and $3.4$–$3.8\text{ mH}$ across references, approximately $1.68\text{ kg}$ |
| **NEMA 17** | STEPPERONLINE 17HS19-2004S | 3 | $0.59\text{ N}\cdot\text{m}$ holding torque, $2.0\text{ A/phase}$, $1.4\ \Omega$, $3.0\text{ mH}$, $0.390\text{ kg}$ |
| **NEMA 11** | YEJMKJ | 2 | $0.080\text{ N}\cdot\text{m}$ holding torque, $0.8\text{ A/phase}$, $6.1\ \Omega$, $4.2\text{ mH}$, $0.115\text{ kg}$ |

The NEMA 23 and NEMA 17 models have published torque-speed information. The NEMA 11 does not have a verified manufacturer torque-speed curve available, so its running performance must be treated more conservatively.

---

#### 7.2. Assign Motors to Robot Joints

| Joint | Function | Selected Motor | Driver |
| :--- | :--- | :--- | :--- |
| **J1** | Base rotation | NEMA 17 | TMC2209 |
| **J2** | Shoulder pitch | NEMA 23 | DM556 |
| **J3** | Elbow pitch | NEMA 23 | DM556 |
| **J4** | Wrist pitch | NEMA 17 | TMC2209 |
| **J5** | Wrist yaw | NEMA 17 | TMC2209 |
| **J6** | Tool roll | NEMA 11 | TMC2209 |
| **Gripper** | Parallel gripper actuation | NEMA 11 | TMC2209 |

This arrangement uses all seven available motors.

The NEMA 23 motors are assigned to J2 and J3 because these joints experience the largest gravity and acceleration loads. The NEMA 17 motors are assigned to J1, J4, and J5. The NEMA 11 motors are assigned to J6 and the independent gripper actuator.

---

#### 7.3. Establish Realistic Operating Speeds

The maximum specified joint speed is $60^\circ/\text{s}$, equivalent to 10 RPM at the joint output. This is a maximum design capability, not a requirement that every joint continuously operate at that speed.

A more practical initial operating target is approximately $30^\circ/\text{s}$, or 5 RPM at the joint output. Heavily loaded joints, particularly J2, may operate more slowly when carrying the full payload.

The motor speed depends on the transmission ratio:

$$\text{Motor speed} = \text{Joint output speed} \times \text{Reduction ratio}$$

The transmission ratios below are preliminary design selections. They provide additional torque multiplication while keeping motor speeds relatively low.

---

#### 7.4. Select Preliminary Transmission Ratios

The Phase 2 design torques are used to establish the required motor torque:

$$T_{\text{motor}} = \frac{T_{\text{design}}}{R\,\eta}$$

A preliminary belt transmission efficiency of 90% ($\eta = 0.90$) is assumed.

| Joint | Design Torque | Preliminary Reduction | Required Motor Torque |
| :--- | ---: | ---: | ---: |
| **J1** | $1.52\text{ N}\cdot\text{m}$ | 6:1 | $0.281\text{ N}\cdot\text{m}$ |
| **J2** | $29.54\text{ N}\cdot\text{m}$ | 20:1 | $1.641\text{ N}\cdot\text{m}$ |
| **J3** | $13.66\text{ N}\cdot\text{m}$ | 12:1 | $1.265\text{ N}\cdot\text{m}$ |
| **J4** | $3.27\text{ N}\cdot\text{m}$ | 12:1 | $0.303\text{ N}\cdot\text{m}$ |
| **J5** | $3.06\text{ N}\cdot\text{m}$ | 12:1 | $0.283\text{ N}\cdot\text{m}$ |
| **J6** | $1.00\text{ N}\cdot\text{m}$ | 20:1 | $0.0556\text{ N}\cdot\text{m}$ |

These reductions are preliminary and must be accommodated by the actual pulley geometry and available space.

The J2 reduction is intentionally higher because it supports the largest gravity load. The J6 reduction is 20:1 rather than the previously considered 42:1. With the corrected 25 mm effective radial offset, the 20:1 reduction provides a reasonable preliminary torque target without requiring an unnecessarily large ratio.

---

#### 7.5. Determine Motor Operating Speeds

At the maximum joint output speed of 10 RPM, the corresponding motor speeds are:

| Joint | Reduction | Motor Speed at 10 RPM Output | Motor Speed at 5 RPM Output |
| :--- | ---: | ---: | ---: |
| **J1** | 6:1 | 60 RPM | 30 RPM |
| **J2** | 20:1 | 200 RPM | 100 RPM |
| **J3** | 12:1 | 120 RPM | 60 RPM |
| **J4** | 12:1 | 120 RPM | 60 RPM |
| **J5** | 12:1 | 120 RPM | 60 RPM |
| **J6** | 20:1 | 200 RPM | 100 RPM |

The 5 RPM output column represents a more practical initial operating target. These speeds are not mandatory operating points; the motion controller can reduce joint speed based on payload, torque demand, and trajectory requirements.

For J6, operating at 5 RPM output requires only 100 RPM motor speed. At this operating point, the calculated motor torque requirement is $0.0556\text{ N}\cdot\text{m}$, compared with the motor's $0.080\text{ N}\cdot\text{m}$ holding torque. This is a plausible preliminary operating condition, although the unavailable NEMA 11 torque-speed curve prevents a definitive running-torque guarantee.

---

#### 7.6. Evaluate Driver Selection

The selected drivers are:

| Driver | Quantity | Assigned Motors |
| :--- | ---: | :--- |
| **BIGTREETECH TMC2209 V1.3** | 5 | J1, J4, J5, J6, gripper |
| **Tofelf DM556** | 2 | J2, J3 |

The TMC2209 supports a 24 V supply and is suitable for the NEMA 11 and NEMA 17 motors when configured within its current and thermal limits. Although the driver is advertised up to 2.0 A RMS and 2.8 A peak, continuous current capability depends on board cooling and thermal conditions.

The DM556 drivers are assigned to the higher-current NEMA 23 motors. Their current settings must be selected using the driver's peak-versus-RMS current table and the motor's rated phase current.

The selected drivers provide the required seven independent motor channels.

---

#### 7.7. Evaluate Power Supply

The robot uses a Mean Well LRS-350-24 power supply with the following specifications:

| Parameter | Specification |
| :--- | ---: |
| **Output voltage** | 24 V |
| **Maximum output current** | 14.6 A |
| **Rated output power** | 350.4 W |

The supply is a reasonable preliminary choice for the seven-motor system. However, motor phase current is not equal to DC supply current, so the seven motor current ratings should not simply be added together.

The final power budget must account for driver losses, motor copper losses, simultaneous acceleration, and the actual duty cycle. The 25% target duty cycle provides some operating margin, but the supply should not be assumed to support every motor simultaneously at maximum current and maximum load without a power measurement.

---

#### 7.8. Preliminary Gripper Actuator Selection

The second NEMA 11 is assigned to the independent parallel gripper actuator.

Its $0.080\text{ N}\cdot\text{m}$ holding torque makes it a compact candidate for the gripper mechanism, particularly if a suitable reduction or screw mechanism is used.

The final gripper transmission ratio cannot be established from the arm mass budget alone. It depends on the required gripping force, finger length, linkage geometry, screw lead (if applicable), and mechanism efficiency. The motor assignment is therefore established, while the gripper-specific transmission design will be completed with the gripper mechanism geometry.

---

#### 7.9. Step 7 Design Summary

| Component | Selected Configuration |
| :--- | :--- |
| **J1 motor** | NEMA 17 |
| **J2 motor** | NEMA 23 |
| **J3 motor** | NEMA 23 |
| **J4 motor** | NEMA 17 |
| **J5 motor** | NEMA 17 |
| **J6 motor** | NEMA 11 |
| **Gripper actuator** | NEMA 11 |
| **Motor count** | 7 |
| **TMC2209 drivers** | 5 |
| **DM556 drivers** | 2 |
| **Power supply** | Mean Well LRS-350-24, 24 V, 350 W |
| **Preliminary J1 reduction** | 6:1 |
| **Preliminary J2 reduction** | 20:1 |
| **Preliminary J3 reduction** | 12:1 |
| **Preliminary J4 reduction** | 12:1 |
| **Preliminary J5 reduction** | 12:1 |
| **Preliminary J6 reduction** | 20:1 |

**Conclusion:** The available motor inventory provides a complete preliminary actuator configuration for the six-joint robot and independent gripper. The NEMA 23 motors are assigned to the high-load shoulder and elbow joints, the NEMA 17 motors to the base and wrist joints, and the NEMA 11 motors to tool roll and gripper actuation. The selected preliminary reductions provide torque multiplication while keeping typical motor speeds lower than the maximum-speed operating case. Final pulley dimensions and transmission packaging will be established during detailed CAD design.

### Step 8. Calculate the Reduction Ratio for Each Joint

**Objective:** Calculate the minimum transmission reduction required for each joint and evaluate the preliminary ratios against the required output torque and operating speed.

---

#### 8.1. Establish the Reduction Ratio Relationships

For a belt-driven joint, the output torque is:

$$T_{\text{output}} = T_{\text{motor}} \times R \times \eta$$

where:
* $T_{\text{output}}$ = output joint torque ($\text{N}\cdot\text{m}$)
* $T_{\text{motor}}$ = motor torque ($\text{N}\cdot\text{m}$)
* $R$ = reduction ratio
* $\eta$ = transmission efficiency

The output speed is:

$$\omega_{\text{output}} = \frac{\omega_{\text{motor}}}{R}$$

Rearranging the torque relationship gives the minimum required reduction:

$$R_{\min} = \frac{T_{\text{design}}}{T_{\text{motor}} \times \eta}$$

A belt transmission efficiency of 90% is assumed:

$$\eta = 0.90$$

The Phase 2 design torque already includes the 10% friction allowance and 1.5 design factor. These factors are not applied again.

---

#### 8.2. Calculate the Theoretical Minimum Reduction

The motor holding torque is used initially to calculate a theoretical minimum reduction. This provides a preliminary screening value, but holding torque is measured at zero speed and is not the same as available running torque.

| Joint | Motor | Holding Torque | Design Torque | Theoretical Minimum Reduction |
| :--- | :--- | ---: | ---: | ---: |
| **J1** | NEMA 17 | $0.59\text{ N}\cdot\text{m}$ | $1.52\text{ N}\cdot\text{m}$ | 2.9:1 |
| **J2** | NEMA 23 | $3.00\text{ N}\cdot\text{m}$ | $29.54\text{ N}\cdot\text{m}$ | 10.9:1 |
| **J3** | NEMA 23 | $3.00\text{ N}\cdot\text{m}$ | $13.66\text{ N}\cdot\text{m}$ | 5.1:1 |
| **J4** | NEMA 17 | $0.59\text{ N}\cdot\text{m}$ | $3.27\text{ N}\cdot\text{m}$ | 6.2:1 |
| **J5** | NEMA 17 | $0.59\text{ N}\cdot\text{m}$ | $3.06\text{ N}\cdot\text{m}$ | 5.8:1 |
| **J6** | NEMA 11 | $0.080\text{ N}\cdot\text{m}$ | $1.00\text{ N}\cdot\text{m}$ | 13.9:1 |

These values represent the minimum ratios based on holding torque alone. They should not be used as final transmission selections because available motor torque decreases as motor speed increases.

---

#### 8.3. Evaluate the Preliminary Reduction Ratios

The preliminary reductions selected in Step 7 are compared with the theoretical minimum ratios.

| Joint | Theoretical Minimum | Selected Reduction | Assessment |
| :--- | ---: | ---: | :--- |
| **J1** | 2.9:1 | 6:1 | Above minimum |
| **J2** | 10.9:1 | 20:1 | Above minimum |
| **J3** | 5.1:1 | 12:1 | Above minimum |
| **J4** | 6.2:1 | 12:1 | Above minimum |
| **J5** | 5.8:1 | 12:1 | Above minimum |
| **J6** | 13.9:1 | 20:1 | Above minimum |

All selected ratios exceed the theoretical holding-torque minimum.

The motor torque required to produce the Phase 2 design torque is:

$$T_{\text{motor,required}} = \frac{T_{\text{design}}}{R \times 0.90}$$

| Joint | Design Torque | Reduction | Required Motor Torque |
| :--- | ---: | ---: | ---: |
| **J1** | $1.52\text{ N}\cdot\text{m}$ | 6:1 | $0.281\text{ N}\cdot\text{m}$ |
| **J2** | $29.54\text{ N}\cdot\text{m}$ | 20:1 | $1.641\text{ N}\cdot\text{m}$ |
| **J3** | $13.66\text{ N}\cdot\text{m}$ | 12:1 | $1.265\text{ N}\cdot\text{m}$ |
| **J4** | $3.27\text{ N}\cdot\text{m}$ | 12:1 | $0.303\text{ N}\cdot\text{m}$ |
| **J5** | $3.06\text{ N}\cdot\text{m}$ | 12:1 | $0.283\text{ N}\cdot\text{m}$ |
| **J6** | $1.00\text{ N}\cdot\text{m}$ | 20:1 | $0.0556\text{ N}\cdot\text{m}$ |

These are the motor torque requirements at the design load, not the motors' verified available running torque.

---

#### 8.4. Evaluate Operating Speeds

The maximum specified joint speed is $60^\circ/\text{s}$, equivalent to 10 RPM. However, the robot does not need to operate at maximum speed continuously.

A more practical initial operating target is $30^\circ/\text{s}$, equivalent to 5 RPM. The motor speed is calculated using:

$$\text{Motor speed} = \text{Joint output speed} \times \text{Reduction ratio}$$

| Joint | Reduction | Motor Speed at $30^\circ/\text{s}$ Output | Motor Speed at $60^\circ/\text{s}$ Output |
| :--- | ---: | ---: | ---: |
| **J1** | 6:1 | 30 RPM | 60 RPM |
| **J2** | 20:1 | 100 RPM | 200 RPM |
| **J3** | 12:1 | 60 RPM | 120 RPM |
| **J4** | 12:1 | 60 RPM | 120 RPM |
| **J5** | 12:1 | 60 RPM | 120 RPM |
| **J6** | 20:1 | 100 RPM | 200 RPM |

The $30^\circ/\text{s}$ operating target keeps motor speeds relatively low. The joints can operate more slowly when carrying heavier loads or performing movements that require greater torque.

The maximum-speed values are included to show the motor speeds that would be required if a joint operated at the full $60^\circ/\text{s}$ specification.

---

#### 8.5. Compare Required Torque with Motor Performance

The calculated motor torque requirements must be compared with available torque at the corresponding motor speed.

* **NEMA 17 motors:** The supplied 24 V, 2 A/phase, half-step curve reports approximately $0.43\text{ N}\cdot\text{m}$ at 90 RPM, $0.42\text{ N}\cdot\text{m}$ at 150 and 300 RPM, $0.39\text{ N}\cdot\text{m}$ at 450 RPM, $0.33\text{ N}\cdot\text{m}$ at 600 RPM, and $0.23\text{ N}\cdot\text{m}$ at 750 RPM. J1, J4, and J5 operate below the first listed point at the $30^\circ/\text{s}$ target, so the curve does not verify their torque there. The curve also uses a different driver from the selected TMC2209.
* **NEMA 23 motors:** The supplied 36 V, 4.2 A/phase, half-step curve reports approximately $2.50$, $2.31$, $2.07$, and $1.84\text{ N}\cdot\text{m}$ at 60, 150, 300, and 420 RPM, respectively. These conditions differ from the robot's listed 24 V supply. The J2 and J3 requirements of $1.641\text{ N}\cdot\text{m}$ and $1.265\text{ N}\cdot\text{m}$ remain preliminary targets, not confirmed operating capabilities.
* **NEMA 11 motor:** A reliable torque-speed curve was not available. At the $30^\circ/\text{s}$ output target, J6 requires approximately $0.0556\text{ N}\cdot\text{m}$ at 100 RPM. This is below the motor's $0.080\text{ N}\cdot\text{m}$ holding torque, but its actual running torque at 100 RPM is not established.

Consequently, the selected ratios provide reasonable preliminary torque multiplication, but final motor performance depends on the actual torque available at the operating speed and driver current setting.

---

#### 8.6. Final Preliminary Reduction Selection

| Joint | Motor | Selected Reduction | Target Output Speed |
| :--- | :--- | ---: | ---: |
| **J1** | NEMA 17 | 6:1 | $30^\circ/\text{s}$ |
| **J2** | NEMA 23 | 20:1 | $30^\circ/\text{s}$ |
| **J3** | NEMA 23 | 12:1 | $30^\circ/\text{s}$ |
| **J4** | NEMA 17 | 12:1 | $30^\circ/\text{s}$ |
| **J5** | NEMA 17 | 12:1 | $30^\circ/\text{s}$ |
| **J6** | NEMA 11 | 20:1 | $30^\circ/\text{s}$ |

The gripper actuator is excluded from this table because its required torque and transmission ratio depend on the gripper's actual mechanism geometry and gripping-force requirement.

**Conclusion:** The preliminary transmission ratios exceed the theoretical minimum reductions calculated from motor holding torque only; this does not prove running-torque feasibility. At a practical $30^\circ/\text{s}$ joint output speed, the resulting motor speeds range from 30 to 100 RPM. The ratios remain candidates for detailed belt and pulley design, with motor capability unresolved until actual torque-speed characteristics and operating loads are verified.

### Step 9. Evaluate Motor Placement and Reflected Inertia

**Objective:** Evaluate motor placement options and their effects on the inertia, torque requirements, and mechanical complexity of the complete robotic arm. Establish a preliminary motor-placement strategy and confirm the initial J1 reduction ratio.

---

#### 9.1. Compare Motor Placement Options

Three general motor-placement configurations are considered.

##### Option 1: Motors Mounted Directly at Their Joints

Each motor is mounted near the joint it drives, with a short belt or direct transmission.

* **Advantages:**
  * Simple transmission layout.
  * Shorter belts and fewer intermediate pulleys.
  * Easier assembly and maintenance.
  * Reduced transmission compliance and backlash.
* **Disadvantages:**
  * Motor housing mass is carried by upstream joints.
  * Downstream joints must accelerate the mass of motors mounted farther along the arm.
  * Increases the inertia and gravity loading of the shoulder and elbow joints.

This configuration is mechanically straightforward but can significantly increase the loading on J2 and J3.

##### Option 2: Motors Mounted Closer to the Base

Motors are moved toward the shoulder or base, with belt transmissions transferring torque to the joints.

* **Advantages:**
  * Reduces the mass carried by downstream links.
  * Reduces the inertia of upstream joints when motor housings are moved closer to their axes.
  * Can improve acceleration performance and reduce the required torque from the shoulder and elbow motors.
* **Disadvantages:**
  * Requires longer belt paths.
  * Adds pulleys, supports, and tensioning hardware.
  * Can introduce additional compliance and belt deflection.
  * Requires careful routing to prevent interference throughout the robot's motion.

This configuration reduces moving mass farther along the arm but increases transmission complexity.

##### Option 3: Remote Belt Transmission

A motor is mounted on a proximal link and drives a more distant joint through a belt transmission.

* **Advantages:**
  * Reduces the amount of motor mass carried by downstream links.
  * Allows motors to be positioned where packaging and cooling are easier.
  * Can reduce the inertia seen by upstream joints.
* **Disadvantages:**
  * Longer belt paths and additional idler pulleys may be required.
  * Belt elasticity and pulley compliance can affect positioning accuracy.
  * Transmission routing becomes more difficult as multiple joints move.
  * The motor's rotor inertia is reflected through the transmission and must be included in the driven-joint inertia calculation.

Remote transmission can reduce moving housing mass, but it does not eliminate the motor's rotor inertia.

---

#### 9.2. Evaluate Motor Housing Mass and Placement

The motor housing mass contributes to the inertia of every upstream joint that carries it.

For a motor treated as a point mass:

$$J = m r^2$$

where:
* $J$ = rotational inertia ($\text{kg}\cdot\text{m}^2$)
* $m$ = motor mass ($\text{kg}$)
* $r$ = perpendicular distance from the joint axis to the motor center of mass ($\text{m}$)

The current Phase 2 model places the wrist motors and gripper actuator relatively far from J2. Their contributions to J2 inertia are:

| Component | Mass | Distance from J2 | Contribution to J2 Inertia |
| :--- | ---: | ---: | ---: |
| **J4 NEMA 17** | 0.390 kg | 0.375 m | $0.05484\text{ kg}\cdot\text{m}^2$ |
| **J5 NEMA 17** | 0.390 kg | 0.400 m | $0.06240\text{ kg}\cdot\text{m}^2$ |
| **J6 NEMA 11** | 0.115 kg | 0.425 m | $0.02077\text{ kg}\cdot\text{m}^2$ |
| **Gripper NEMA 11** | 0.115 kg | 0.450 m | $0.02329\text{ kg}\cdot\text{m}^2$ |

The combined motor housing contribution is approximately:

$$J_{\text{motors}} = 0.1613\text{ kg}\cdot\text{m}^2$$

This represents approximately 23.5% of the previously calculated J2 inertia of $0.68738\text{ kg}\cdot\text{m}^2$. Therefore, moving some wrist motors closer to J3 could meaningfully reduce the inertia that J2 must accelerate.

As an illustrative comparison, if these four motors were relocated to approximately 0.20 m from J2, their combined housing contribution would decrease to approximately $0.0414\text{ kg}\cdot\text{m}^2$. This would reduce the modeled J2 inertia by approximately $0.120\text{ kg}\cdot\text{m}^2$, or 17.5%.

This is a theoretical comparison. It does not include the additional mass and inertia of remote belts, pulleys, brackets, and supports.

---

#### 9.3. Evaluate Reflected Motor Inertia

When a motor drives a joint through a reduction transmission, the motor rotor inertia is reflected to the output joint.

For an ideal reduction:

$$J_{\text{reflected}} = J_{\text{motor}} \times R^2$$

where:
* $J_{\text{reflected}}$ = motor rotor inertia reflected to the joint output
* $J_{\text{motor}}$ = motor rotor inertia
* $R$ = transmission reduction ratio

This relationship is important because increasing the reduction ratio also increases the motor rotor inertia reflected to the output.

Available candidate motor rotor inertia information is:

| Motor | Rotor Inertia |
| :--- | :--- |
| **NEMA 23** | Unconfirmed: one reference lists $3.4 \times 10^{-5}\text{ kg}\cdot\text{m}^2$ (340 g·cm²); another omits the value |
| **NEMA 11** | $8.5 \times 10^{-7}\text{ kg}\cdot\text{m}^2$ |
| **NEMA 17** | Not established |

Using the preliminary transmission ratios:

| Joint | Motor | Reduction | Reflected Rotor Inertia |
| :--- | :--- | ---: | ---: |
| **J2** | NEMA 23 | 20:1 | $0.0136\text{ kg}\cdot\text{m}^2$ (conditional on the unconfirmed rotor value) |
| **J3** | NEMA 23 | 12:1 | $0.00490\text{ kg}\cdot\text{m}^2$ (conditional on the unconfirmed rotor value) |
| **J6** | NEMA 11 | 20:1 | $0.000340\text{ kg}\cdot\text{m}^2$ |

If the reported NEMA 23 rotor inertia is confirmed for the installed revision, its reflected values are approximately 2.0% of the modeled J2 load inertia and 2.6% of the J3 load inertia. The J6 reflected inertia is approximately 22.1% of its modeled load inertia.

The J6 result is particularly important because its downstream mechanism has relatively low inertia. The motor rotor inertia is therefore a more significant portion of the total joint inertia.

These values exclude pulley inertia and other transmission components. They also use an ideal transmission approximation.

---

#### 9.4. Select a Preliminary Motor Placement Strategy

The recommended configuration uses a combination of joint-mounted and remotely driven motors.

| Joint | Motor Placement | Preliminary Arrangement |
| :--- | :--- | :--- |
| **J1** | Fixed to stationary base | Motor drives the rotating arm platform through a belt reduction |
| **J2** | Near shoulder axis | NEMA 23 mounted close to the shoulder joint |
| **J3** | On upper arm, near J2 | NEMA 23 mounted approximately 75 mm from the J2 axis and drives J3 through a belt |
| **J4** | Near J3 or on proximal forearm | NEMA 17 with a remote belt transmission to the wrist pitch axis |
| **J5** | Near J3 or on proximal forearm | NEMA 17 with a remote belt transmission to the wrist yaw axis |
| **J6** | Near wrist assembly | NEMA 11 drives the tool roll axis through a compact reduction |
| **Gripper** | Near wrist or gripper assembly | NEMA 11 drives the independent parallel gripper mechanism |

* The J2 and J3 motors remain near their respective structural joints because these joints have the largest torque requirements.
* The J4 and J5 motors are candidates for remote mounting near the elbow or proximal forearm. This reduces the motor housing mass carried near the end of the arm, although the final arrangement depends on available space and belt routing.
* The J6 motor should remain near the wrist because its tool-roll transmission is relatively compact and its rotor inertia is already significant compared with the downstream mechanism inertia.
* The gripper actuator should also remain near the gripper unless the final gripper mechanism allows a practical remote drive.

---

#### 9.5. Establish the Preliminary J1 Reduction Ratio

J1 rotates the complete arm about its vertical axis. Its gravity torque about the vertical axis is approximately zero, but it must accelerate the rotational inertia of the entire arm.

The Phase 2 model estimates:

$$J_{J1} = 0.88157\text{ kg}\cdot\text{m}^2$$

The angular acceleration requirement is:

$$\alpha = 1.0472\text{ rad/s}^2$$

Therefore, the estimated acceleration torque is:

$$T_{\text{acceleration}} = J \alpha = 0.88157 \times 1.0472 = 0.9232\text{ N}\cdot\text{m}$$

Including the existing 10% friction allowance and 1.5 design factor:

$$T_{\text{design}} = 1.65 \times 0.9232 = 1.52\text{ N}\cdot\text{m}$$

The candidate NEMA 17 motor has a listed holding torque of $0.59\text{ N}\cdot\text{m}$. Using a 90% belt efficiency, the theoretical minimum reduction based on holding torque is:

$$R_{\min} = \frac{1.52}{0.59 \times 0.90} = 2.86:1$$

A 6:1 reduction is retained as a preliminary candidate.

* At the maximum output speed of 10 RPM:
  $$\text{Motor speed} = 10 \times 6 = 60\text{ RPM}$$
* At the nominal output speed of 5 RPM:
  $$\text{Motor speed} = 5 \times 6 = 30\text{ RPM}$$

The motor torque required to produce the J1 design torque is:

$$T_{\text{motor}} = \frac{1.52}{6 \times 0.90} = 0.281\text{ N}\cdot\text{m}$$

The $0.281\text{ N}\cdot\text{m}$ figure is a calculated motor-torque requirement, not evidence that the motor can provide it while running. The supplied NEMA 17 curve begins at 90 RPM and does not establish available torque at either the 30 RPM nominal or 60 RPM maximum J1 motor speed. It also uses different test conditions from the proposed TMC2209 configuration. The 6:1 ratio remains a preliminary candidate; verify torque at operating speed with applicable manufacturer data or a controlled test using the actual motor, driver, and supply.

---

#### 9.6. Final Preliminary Motor and Transmission Configuration

| Joint | Motor | Driver | Preliminary Reduction | Placement |
| :--- | :--- | :--- | ---: | :--- |
| **J1** | NEMA 17 | TMC2209 | 6:1 | Stationary base |
| **J2** | NEMA 23 | DM556 | 20:1 | Near shoulder |
| **J3** | NEMA 23 | DM556 | 12:1 | Upper arm, near J2 |
| **J4** | NEMA 17 | TMC2209 | 12:1 | Proximal forearm or near J3 |
| **J5** | NEMA 17 | TMC2209 | 12:1 | Proximal forearm or near J3 |
| **J6** | NEMA 11 | TMC2209 | 20:1 | Near wrist |
| **Gripper** | NEMA 11 | TMC2209 | To be determined | Near gripper |

**Conclusion:** A hybrid motor-placement strategy is selected to balance mechanical simplicity, moving mass, and transmission complexity. The high-load J2 and J3 motors remain close to their respective joints, while the J4 and J5 motors are candidates for proximal mounting with remote belt transmissions. J6 and the gripper actuator remain near the wrist and tool assembly. The preliminary J1 reduction is 6:1, providing a reasonable starting point for detailed pulley design.
# Legacy detailed transmission analysis

This filename is misspelled and the long analysis below is retained as a planning reference, not the current concise requirements summary. Use [J1 transmission requirements](transmission-requirements.md) for the current preliminary values and unresolved checks. Values and component ratings in this legacy analysis still require verification.
