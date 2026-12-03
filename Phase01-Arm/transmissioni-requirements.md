## Phase 3 — Determine the Motor and Transmission Requirements

**Objective:** Establish whether the available motors can meet the calculated requirements.

---

### Step 7. Evaluate the Available Motors

**Objective:** Identify the available motor specifications and determine whether each motor and its assigned driver can provide sufficient torque and speed for the intended joint operation.

#### Preliminary Motor Allocation

| Joint | Motor | Driver | Quantity |
| :--- | :--- | :--- | :--- |
| **J1** | NEMA 17 – STEPPERONLINE 17HS19-2004S | BIGTREETECH TMC2209 V1.3 | 1 |
| **J2** | NEMA 23 – STEPPERONLINE 23HS45-4204S | Tofelf DM556 | 1 |
| **J3** | NEMA 23 – STEPPERONLINE 23HS45-4204S | Tofelf DM556 | 1 |
| **J4** | NEMA 17 – STEPPERONLINE 17HS19-2004S | BIGTREETECH TMC2209 V1.3 | 1 |
| **J5** | NEMA 11 – YEJMKJ | BIGTREETECH TMC2209 V1.3 | 1 |
| **J6** | NEMA 11 – YEJMKJ | BIGTREETECH TMC2209 V1.3 | 1 |

*Note: This is a preliminary specification table—not confirmation that all six motors are physically on hand.*

#### Motor Specifications

Values are taken from preliminary product listings and associated documentation until exact inventory models are confirmed:

| Parameter | NEMA 11 | NEMA 17 | NEMA 23 |
| :--- | :--- | :--- | :--- |
| **Model** | YEJMKJ | 17HS19-2004S | 23HS45-4204S |
| **Holding torque** | $0.080\text{ N}\cdot\text{m}$ | $0.59\text{ N}\cdot\text{m}$ | $3.0\text{ N}\cdot\text{m}$ |
| **Rated current** | $0.8\text{ A/phase}$ | $2.0\text{ A/phase}$ | $4.2\text{ A/phase}$ |
| **Phase resistance** | $6.1\ \Omega$ | $1.4\ \Omega$ | $0.88\ \Omega$ |
| **Inductance** | $4.2\text{ mH}$ | $3.0\text{ mH}$ | $3.4\text{ mH}$ |
| **Step angle** | $1.8^\circ$ | $1.8^\circ$ | $1.8^\circ$ |
| **Dimensions** | $28 \times 28 \times 30.8\text{ mm}$ | $42 \times 42 \times 47\text{ mm}$ | $57 \times 57 \times 114\text{ mm}$ |
| **Mass** | $0.115\text{ kg}$ | $0.390\text{ kg}$ | $1.68\text{ kg}$ |
| **Rotor inertia** | $8.5\text{ g}\cdot\text{cm}^2$ | Not verified | Not verified |

#### Torque-Speed Characteristics

Holding torque is the maximum torque at zero speed and drops off as speed increases, so it cannot be used directly to set operating capability. Maximum practical operating speed must come from torque-speed behavior against load torque rather than a listing RPM:
* **NEMA 11:** No manufacturer torque-speed curve established; listed holding torque is $0.080\text{ N}\cdot\text{m}$.
* **NEMA 17:** Available curve at $24\text{ V}$ and $2.0\text{ A/phase}$ shows roughly $0.42\text{ N}\cdot\text{m}$ across much of the lower-speed range, dropping at higher speeds; must be verified under actual motor and driver operating conditions.
* **NEMA 23:** Available curve is specified at $36\text{ V}$ and $4.2\text{ A/phase}$ and cannot be directly assumed for the current $24\text{ V}$ supply.

#### Driver and Power Supply Compatibility

| Component | Model | Relevant Specifications |
| :--- | :--- | :--- |
| **NEMA 11 / NEMA 17 drivers** | BIGTREETECH TMC2209 V1.3 | $24\text{ V}$ supply; advertised $2.0\text{ A}$ continuous and $2.8\text{ A}$ peak |
| **NEMA 23 drivers** | Tofelf DM556 | $24\text{–}50\text{ V}$ input; adjustable $1.0\text{–}5.6\text{ A}$ output |
| **Power supply** | Mean Well LRS-350-24 | $24\text{ V}$, $14.6\text{ A}$, $350\text{ W}$ |

* **TMC2209 compatibility:** Provisionally suitable for NEMA 11 motors; NEMA 17 motors sit right at the advertised $2.0\text{ A}$ continuous limit, so continuous current capability and thermal performance need verification.
* **DM556 compatibility:** Accepts the $24\text{ V}$ supply per listing, but check the actual driver current table for peak vs. RMS motor current—available current may sit slightly below the NEMA 23's $4.2\text{ A/phase}$ rating.

#### Motor Placement and Preliminary Assessment

Current allocation puts NEMA 23 motors on **J2** and **J3**, and NEMA 17 / NEMA 11 motors on the wrist and base joints, with the J3 motor carried on the moving upper arm roughly $75\text{ mm}$ from the J2 axis. This represents a preliminary trade-off among motor torque, moving mass, and mechanical complexity; motor placement and reflected rotor inertia are evaluated in Step 9.

#### Verification Checklist Before Final Motor Selection

1. Confirm exact motor models match physical inventory.
2. Verify NEMA 17 torque-speed curve under actual $24\text{ V}$ TMC2209 setup.
3. Obtain torque-speed data for the NEMA 11 motors.
4. Obtain or measure NEMA 23 torque-speed performance at $24\text{ V}$ with Tofelf DM556 drivers.
5. Confirm driver current settings, thermal limits, and motor compatibility.
6. Verify rotor inertia for NEMA 17 and NEMA 23 motors.
7. Determine practical operating speeds from required joint speeds and candidate transmission ratios.

* **Deliverable:** Preliminary motor and driver allocation with identified performance limitations. Final motor suitability and reduction ratios follow in Steps 8 and 9 using required joint torque and speed.

