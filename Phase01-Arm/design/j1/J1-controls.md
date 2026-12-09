
# Actual J1 (and Full-Arm) Closed-Loop Control Design Guide

## Bridging the MMAE 443 Course Model to the Real 6-DOF Robotic Arm Hardware

---

# 1. What Is Needed First for Accurate Actual J1 Control

Before tuning a single PID gain on the physical J1 assembly, there is a critical mismatch between the MMAE 443 course model and the actual current J1 design that must be corrected.

**Applying the course PID gains directly to the real J1 will likely cause severe oscillation, step loss, and integral windup.**

## 1.1 Course Project Model vs. Actual J1 Hardware

| Parameter | MMAE 443 Course Model | Actual Current J1 Design | Control Impact |
|---|---|---|---|
| Motor | NEMA 23 (23HS45-4204S), 3.0 N·m holding | NEMA 17 (17HS19-2004S), 0.59 N·m holding (~0.43 N·m dynamic) | 5.1× to 7.0× less torque and stiffness |
| Driver | Tofelf DM556 (STEP/DIR) | BIGTREETECH TMC2209 V1.3 (STEP/DIR + UART, 24 V) | Faster PWM current loop (~0.3–0.5 ms), but tighter thermal ceiling near 2.0 A RMS |
| Transmission | 10:1 HTD 3M (16T/160T), rigid | 6:1 HTD 3M, 9 mm (20T/120T), 3D-printed pulleys | Lower torque multiplication; 2.78× higher reflected arm inertia at motor per unit arm inertia |
| Arm Inertia ($J_{arm}$) | 0.24 kg·m² (fixed point mass) | 0.086–0.888 kg·m² (folded unloaded to extended 2 kg payload) | 10.3× inertia swing across arm poses and payloads |
| Motor-Side Inertia ($J_{eq,m}$) | 0.002434 kg·m² (71:1 load/rotor) | 0.00240–0.02466 kg·m² (up to ~3,000:1 load/rotor) | Natural frequency drops 8.4×, from 248 rad/s to 29.5 rad/s (4.7 Hz) |
| Winding $L_w/R_w$ | 3.40 mH / 0.88 Ω = 3.864 ms | 3.0 mH / 1.4 Ω = 2.143 ms (±20%) | Smaller electrical lag, but still non-negligible in open-loop stepper resonance |
| Damping / Friction | Assumed ζ = 0.70, implying $b_{eq,j}=84.59$ N·m·s/rad (unphysically huge viscous drag) | Low viscous damping ($b_j \approx 0.15–0.50$ N·m·s/rad) plus large Coulomb/stiction (~0.66–0.90 N·m) | Stiction dominates low-speed accuracy; low viscous damping causes ringing without active damping |
| Encoder Placement | MT6701 on motor shaft only | MT6701 coaxial on J1 output shaft (optional dual-encoder setup) | Output encoder sees belt compliance and backlash directly (non-collocated control) |

## 1.2 Seven Prerequisites for Accurate Physical J1 Control

### 1. Deterministic High-Rate Control Loop (≥500–1000 Hz)

Run the position/velocity loop using a hardware timer interrupt (Teensy 4.1 or ESP32), NOT inside a variable-rate serial or ROS2 loop.

Requirements:

- Keep total sensing and computation latency below 1 ms.
- Use MT6701 SSI/SPI at 1–4 MHz or ABZ quadrature.
- Avoid 100 kHz I2C for the primary high-rate feedback loop.

### 2. Smooth Trajectory Generation (S-Curve or Trapezoidal Profile)

Never feed a raw step input into a stepper carrying a 3,000:1 inertia mismatch.

Initial motion limits:

| Operating Condition | Maximum Joint Speed | Maximum Acceleration |
|---|---:|---:|
| Loaded nominal | 30°/s | 30–45°/s² |
| Unloaded maximum | 60°/s | 60°/s² |

These limits help ensure the NEMA 17 does not exceed its dynamic pull-out torque.

### 3. Closed-Loop Step-Rate / Velocity-Command Architecture

A TMC2209 in STEP/DIR mode accepts step pulses, not torque commands.

The microcontroller should convert the PID and feedforward output into a bounded step velocity (Hz) or microstep phase correction.

Required features:

- Integral anti-windup.
- Step-rate saturation.
- Acceleration and deceleration limiting.
- Velocity-command slew-rate limiting.

### 4. TMC2209 Mode Configuration (SpreadCycle, Not StealthChop2)

Disable StealthChop2 for dynamic robotic motion, or configure a very low TPWMTHRS switchover.

SpreadCycle is preferred because StealthChop2 can reduce mid-speed torque and introduce phase lag during fast acceleration.

Recommended configuration:

- SpreadCycle operation.
- 16 or 32 microsteps.
- `intpol = 1` for 256-step interpolation.
- Verify active cooling if operating above 1.4–1.6 A RMS.

### 5. Friction Compensation and Deadband Handling

J1 uses a central 6807-2RS candidate and eight 608-2RS peripheral rollers running on a captured track. The previously estimated ~0.90 N·m breakaway stiction used 6001 roller assumptions and is obsolete; re-estimate friction with the selected 608 bearings and validate it on the assembled mechanism.

Without velocity-sign Coulomb feedforward and clamped integral anti-windup, J1 may exhibit stick-slip hunting around the target.

### 6. Encoder Rollover, Safe Homing, and J1 Travel Limits

J1 uses a single-turn MT6701 output encoder and a separate Hall sensor/magnet home reference. Mechanical hard stops limit total J1 travel to 350° (nominally −175° to +175° from calibrated home). Rehome after power loss; do not enable normal motion or software limits until homing succeeds.

Software requirements:

- Unwrap the MT6701 0°/360° transition using signed deltas between consecutive samples.
- Reject implausible encoder jumps and invalidate the home reference if tracking continuity is lost.
- Enforce software travel limits inboard of the hard stops by the validated stopping-distance and tolerance margin.
- Use the absolute encoder reading and calibrated home offset to select a homing direction toward the Hall reference without crossing the nearer hard stop; fail closed if a safe path cannot be established.
- Bound homing by the available safe path and timeout. The homing utility rejects travel budgets above 350°, but a global travel cap alone does not guarantee clearance from a hard stop.
- Use a two-pass Hall homing sequence: stop on first detection, back off until release and clearance, then approach slowly and capture the MT6701 reference after a confirmed stop.
- Report homing faults explicitly; never treat the Hall event as a hard stop or E-stop.
- Verify the 3.3 V-safe logic interface for the 5 V HiLetgo 3144E/A3144 Hall module.
- Verify hard-stop strength, Hall repeatability, homing stopping distance, cable clearance, and the final software-limit margin on hardware.

### 7. Hardware Fail-Safes

Implement:

- **Following-error E-stop:** For example, trigger if $|\theta_{ref}-\theta_j|>5°$ for more than 150 ms.
- **Encoder health checks:** Monitor MT6701 magnet-too-weak and magnet-too-strong status bits.
- **Motion saturation:** Enforce step-rate and acceleration limits.
- **Stall detection:** Detect sustained disagreement between commanded and measured motion.

---

# 2. Realistic Physical Plant and Friction Model for Actual J1

## 2.1 Realistic Friction Budget

### Why Phase 2 Underestimated J1 Losses

Phase 2 assumed friction equal to 10% of acceleration torque:

$$
\tau_f=0.092\text{ N}\cdot\text{m}
$$

Modeling the actual Step 11 mechanical components under the 7.62 kg moving arm:

$$
W=7.62(9.81)=74.7\text{ N}
$$

The overturning moment is:

$$
M=20.92\text{ N}\cdot\text{m}
$$

For a 240 mm bearing/roller spacing:

$$
F_{couple}=\frac{20.92}{2(0.12)}=87.2\text{ N per side}
$$

The estimated total contact normal load across the lower and upper rollers is approximately:

$$
F_N\approx249\text{ N}
$$

The following are preliminary screening estimates, not a validated friction budget. The peripheral-bearing estimate from the former 6001 design is withdrawn:

| Friction Source | Engineering Basis | Estimated J1 Torque |
|---|---|---:|
| Central 6807-2RS bearing | 35 × 47 × 7 mm, dual rubber contact seals (2RS) | 0.035 N·m (0.02–0.05) |
| Peripheral 608-2RS rollers (8×) | 4 lower + 4 upper rollers; $r=11$ mm, $R_{track}=120$ mm; seal drag and load distribution TBD | TBD; prior 6001-based estimate withdrawn |
| Steel-on-polymer track rolling resistance | Steel outer races on 3D-printed PET-CF/PC track, $c_{rr}\approx0.008$, $F_N\approx249$ N, $R=0.12$ m | 0.239 N·m (0.15–0.45) |
| HTD 3M belt pretension and hysteresis | No-load belt flexing and pulley hub drag | 0.050 N·m (0.03–0.08) |
| Cable bundle drag | Flexing wiring harness across J1 passage | 0.030 N·m (0.02–0.06) |

### Friction and Torque Margin After the Bearing Update

The former totals ($\tau_{c,J1}=0.663$ N·m and $\tau_{s,J1}=0.895$ N·m), their motor-side equivalents, and the derived peak-torque/margin figures were based on the 6001 roller layout. They are withdrawn and must not be used for tuning or motor sizing with eight 608-2RS rollers.

Recalculate the total after verifying the actual bearing seal drag, support loads, track rolling resistance, and assembly preload/clearance. Then measure breakaway and running torque on the completed J1 assembly and recompute the motor torque margin using the selected motor/driver operating conditions.

### Recommended Hardware and Control Improvements

1. **Measure friction for the selected eight 608-2RS rollers.**

   Compare shielded or lower-drag variants only if measured friction compromises the torque margin; retain the selected bearing size and count unless the load and packaging analysis is revised.

2. **Limit loaded extended J1 acceleration to 30–40°/s².**

   This reduces the required acceleration torque; verify the remaining margin after updating the friction model.

## 2.2 Nonlinear Stribeck Friction Model

Use a continuous Stribeck plus viscous friction model in simulation to avoid stiff numerical chattering at zero velocity.

$$
\begin{aligned}
\tau_f(\dot{\theta}_j)
=&\left[\tau_c+(\tau_s-\tau_c)
\exp\left(-\left(\frac{\dot{\theta}_j}{v_s}\right)^2\right)\right]\\
&\cdot\tanh\left(\frac{\dot{\theta}_j}{\epsilon_v}\right)
+b_{visc,j}\dot{\theta}_j
\end{aligned}
$$

Parameters:

| Parameter | Value | Description |
|---|---:|---|
| $\tau_c$ | TBD | Fit from measured Coulomb friction with the selected bearing layout |
| $\tau_s$ | TBD | Fit from measured breakaway stiction with the selected bearing layout |
| $v_s$ | 0.05 rad/s | Stribeck transition speed (~2.9°/s) |
| $\epsilon_v$ | 0.005 rad/s | Numerical smoothing parameter |
| $b_{visc,j}$ | TBD | Fit from measured viscous drag |

The former $\tau_c$, $\tau_s$, and viscous-drag estimates predate the eight-bearing 608-2RS layout; replace them with measurements before using this model for controller tuning.

The fitted viscous damping term can represent grease, belt hysteresis, and stepper back-EMF damping.

This is substantially lower than the course model's artificial:

$$
b_{eq,j}=84.59\text{ N}\cdot\text{m}\cdot\text{s/rad}
$$

## 2.3 Updated Linearized Third-Order Plant for Actual J1

The following model maintains the mathematical framework used in MMAE 443 so the MATLAB analysis maps directly to the course project.

$$
G_{p,J1}(s)=
\frac{\theta_j(s)}{\theta_{j,cmd}(s)}
=
\frac{K_s}
{\tau_iJ_{eq,m}s^3+
(J_{eq,m}+\tau_i b_{eq,m})s^2+
b_{eq,m}s+K_s}
$$

### Actual J1 Worst-Case Baseline (Loaded Extended)

| Parameter | Value |
|---|---:|
| Transmission ratio, $N$ | 6 (120T/20T) |
| Stepper electrical cycles/rev, $p$ | 50 |
| Dynamic motor torque, $T_{max,dyn}$ | 0.43 N·m |
| Motor stiffness, $K_s=pT_{max,dyn}$ | 21.5 N·m/rad |
| Holding-torque stiffness upper bound | 29.5 N·m/rad |
| Motor inertia, $J_m$ | $8.2\times10^{-6}$ kg·m² |
| Loaded extended arm inertia, $J_{arm,max}$ | 0.88757 kg·m² |
| Electrical time constant, $\tau_i=L_w/R_w$ | 0.002143 s |
| Effective damping ratio, $\zeta_{mech,eff}$ | 0.25 |

Motor-side equivalent inertia:

$$
J_{eq,m}=J_m+\frac{J_{arm,max}}{N^2}
$$

$$
J_{eq,m}=8.2\times10^{-6}+\frac{0.88757}{6^2}
$$

$$
\boxed{J_{eq,m}=0.024663\text{ kg}\cdot\text{m}^2}
$$

The equivalent inertia varies with configuration:

| Configuration | $J_{eq,m}$ |
|---|---:|
| Loaded extended | 0.024663 kg·m² |
| Unloaded extended | 0.010774 kg·m² |
| Unloaded folded | 0.002397 kg·m² |

Electrical time constant:

$$
\tau_i=\frac{L_w}{R_w}
=\frac{0.0030}{1.4}
$$

$$
\boxed{\tau_i=0.002143\text{ s}}
$$

### Effective Damping

Using the assumed effective mechanical damping ratio:

$$
b_{eq,m}=2\zeta\sqrt{J_{eq,m}K_s}
$$

$$
b_{eq,m}=2(0.25)\sqrt{0.024663(21.5)}
$$

$$
\boxed{b_{eq,m}=0.36409\text{ N}\cdot\text{m}\cdot\text{s/rad}}
$$

### Resulting Actual J1 Plant

Substituting the parameters:

$$
\boxed{
G_{p,J1}(s)=
\frac{21.5}
{5.2849\times10^{-5}s^3+
0.025443s^2+
0.36409s+
21.5}
}
$$

### Open-Loop Poles (Loaded Extended)

The estimated poles are:

$$
s_1=-468.6\text{ s}^{-1}
$$

$$
s_{2,3}=-6.42\pm j28.76\text{ rad/s}
$$

Dominant natural frequency:

$$
\omega_n=29.5\text{ rad/s}\approx4.70\text{ Hz}
$$

Effective damping ratio:

$$
\zeta_d=0.218
$$

This indicates approximately 50% open-loop overshoot.

### Open-Loop Stability Warning at Low Physical Damping

Using pure viscous damping alone ($b_{eq,j}=0.15–1.50$ N·m·s/rad) with the 2.143 ms winding $L/R$ lag can push the open-loop complex poles into the right-half plane.

This represents the modeled stepper mid-band resonance phenomenon.

With a faster TMC2209 PWM current loop ($\tau_i\approx0.40$ ms):

- Open-loop stability is predicted to hold down to approximately 0.30 N·m·s/rad.
- The system may remain very lightly damped.
- Estimated damping ratios can be as low as 0.004–0.05.

This motivates closed-loop active damping on the physical J1.

---

# 3. Retuned Controllers for Actual J1

## 3.1 Analytical Pole-Placement Filtered PID

The following design updates the MMAE 443 analytical pole-placement approach for the actual J1 plant.

The fixed closed-loop pole sum is:

$$
-\frac{a_2}{a_3}
=
-\frac{0.025443}{5.2849\times10^{-5}}
$$

$$
\boxed{-481.43\text{ s}^{-1}}
$$

Rather than using the course project's aggressive desired poles:

$$
-100,\quad -200,\quad -153\pm j200
$$

the actual J1 design uses slower dominant poles within the estimated NEMA 17 torque bandwidth.

### Desired Closed-Loop Poles

Choose:

$$
p_{1,2}=-15\pm j15
$$

$$
p_3=-45
$$

The fourth pole is selected to preserve the fixed pole sum:

$$
p_4=-481.43-(-15-15-45)
$$

$$
\boxed{p_4=-406.43}
$$

This leaves the fast electrical pole near its natural open-loop location.

### Desired Characteristic Polynomial

Matching the monic desired polynomial:

$$
\boxed{
s^4+481.43s^3+32282.25s^2+
751824.0s+8230207.5=0
}
$$

produces the following proposed PID gains:

| Gain / Parameter | MMAE 443 Course Value | Actual J1 Retuned Value | Reason for Change |
|---|---:|---:|---|
| Proportional ($K_p$) | 0.5778 | 0.8481 | Scaled for $K_s=21.5$ instead of 150 |
| Integral ($K_i$) | 79.578 | 0.2314 | Reduced to match the 4.7 Hz mechanical bandwidth and avoid windup |
| Derivative ($K_d$) | 0.005356 | 0.06242 | Increased to actively damp the heavy, lightly damped arm |
| Derivative filter ($N$) | 1000 rad/s | 150–200 rad/s (24–32 Hz) | Limits amplification of MT6701 quantization and magnetic noise |
| Reference prefilter | Cancels closed-loop zeros | S-curve trajectory generator + optional $F(s)$ | Hardware uses motion-profiled references instead of raw step inputs |

**Important:** These are proposed model-based gains, not validated physical hardware gains. They should not be loaded onto the real J1 without verifying the plant, motor torque-speed curve, driver current, and actual transmission stiffness.

## 3.2 Practical Hardware Control Architecture

### Teensy 4.1 / ESP32 + TMC2209

On real hardware, a stepper driver accepts step frequency ($f_{step}$), not direct torque commands.

The recommended practical architecture is:

**Feedforward + Velocity-Command PID + Friction Compensation**

$$
\begin{aligned}
\omega_{j,cmd}(t)=
&\underbrace{\dot{\theta}_{ref}(t)}_{\text{Velocity FF}}\\
&+\underbrace{K_a\ddot{\theta}_{ref}(t)}_{\text{Acceleration / Phase-Lead FF}}\\
&+\underbrace{
K_{p,v}e_\theta(t)
+K_{i,v}\int e_\theta\,dt
+K_{d,v}\dot e_{\theta,filt}(t)
}_{\text{Filtered PID Position Trim}}\\
&+\underbrace{\omega_{fric}(\dot{\theta}_{ref},e_\theta)}_{\text{Friction Compensation}}
\end{aligned}
$$

### Converting Joint Velocity to STEP Pulse Rate

The commanded joint velocity is converted into a TMC2209 STEP pulse frequency:

$$
f_{step}=
\frac{\omega_{j,cmd}}{2\pi}
N(200\mu_{step})
$$

For J1:

- Transmission ratio: $N=6$
- Motor resolution: 200 full steps/revolution
- Microstepping: $\mu_{step}=16$

Steps per joint radian:

$$
\frac{6(200)(16)}{2\pi}
=
\boxed{3055.77\text{ microsteps/rad}}
$$

Equivalent joint resolution:

$$
\boxed{53.333\text{ microsteps/degree}}
$$

### Recommended Initial Bench-Tuning Gains

These gains are intended as conservative starting values for velocity-command mode.

The output units are rad/s per radian of position error.

| Parameter | Initial Value | Description |
|---|---:|---|
| $K_{p,v}$ | 6.0 s⁻¹ | Position-error proportional velocity correction |
| $K_{i,v}$ | 12.0 s⁻² | Integral velocity correction |
| $K_{d,v}$ | 0.08–0.15 | Filtered derivative damping |
| $K_{v,ff}$ | 1.0 | Nominal velocity feedforward |
| $K_a$ | 0.01–0.03 s | Acceleration/torque lead feedforward |
| Derivative cutoff | 20–30 Hz | Limits measurement noise amplification |
| Integral clamp | ±0.15 rad/s | Prevents excessive windup |

For example, a 1° position error with $K_{p,v}=6.0$ s⁻¹ produces:

$$
\omega_{cmd}=6(1^\circ)
$$

$$
\boxed{\omega_{cmd}=6^\circ/\text{s}}
$$

Use conditional integration anti-windup and velocity-command saturation.

---

# 4. Dual-Encoder Architecture: MT6701 on Both the NEMA 17 Shaft and J1 Output Shaft

Mounting an MT6701 on both the NEMA 17 motor shaft ($\theta_m$) and J1 output shaft ($\theta_j$) transforms J1 from a basic closed-loop stepper into a dual-loop flexible-joint servo.

## 4.1 Why a Single Output Encoder Has a Performance Limit

The preliminary NEMA 17-to-platform drive uses a 405 mm HTD 3M, 9 mm belt candidate (the listing describes rubber with reinforced nylon cords), together with 3D-printed PET-CF/PC pulleys and a slotted printed motor mount. The supplied URL identifies a 420 mm/140-tooth variant, so verify the selected 405 mm/135-tooth option before ordering.

These components introduce finite torsional compliance:

$$
K_{trans,j}\approx250–800\text{ N}\cdot\text{m/rad}
$$

For comparison, an ideal steel-pulley belt alone is estimated at approximately:

$$
K_{trans,j}\approx1380\text{ N}\cdot\text{m/rad}
$$

Estimated tooth/hub backlash:

$$
0.05^\circ–0.25^\circ
$$

This creates a two-inertia flexible-joint system.

### Motor-Side Dynamics

$$
\begin{aligned}
J_m\ddot{\theta}_m+b_m\dot{\theta}_m
&+\frac{K_{trans,j}}{N}
\left(\frac{\theta_m}{N}-\theta_j\right)\\
&+\frac{b_{trans,j}}{N}
\left(\frac{\dot{\theta}_m}{N}-\dot{\theta}_j\right)
=\tau_m
\end{aligned}
$$

### Arm-Side Dynamics

$$
\begin{aligned}
J_{arm}\ddot{\theta}_j+b_j\dot{\theta}_j+\tau_f(\dot{\theta}_j)
=&K_{trans,j}\left(\frac{\theta_m}{N}-\theta_j\right)\\
&+b_{trans,j}\left(\frac{\dot{\theta}_m}{N}-\dot{\theta}_j\right)
+\tau_d
\end{aligned}
$$

### Estimated Anti-Resonance Frequency

$$
\omega_{ar}=
\sqrt{\frac{K_{trans,j}}{J_{arm}}}
$$

Using:

- $K_{trans,j}=400$ N·m/rad
- $J_{arm}=0.888$ kg·m²

$$
\omega_{ar}=\sqrt{\frac{400}{0.888}}
$$

$$
\boxed{\omega_{ar}=21.2\text{ rad/s}=3.38\text{ Hz}}
$$

The belt compliance creates a flexible transmission mode that must be considered when designing the feedback bandwidth.

With only an output encoder, excessive derivative gain can excite belt and pulley resonance, potentially causing motor chatter inside the backlash zone.

## 4.2 Dual-Encoder Comparison and Sensor Resolution

| Measurement / Capability | Motor-Shaft MT6701 Only | Output-Shaft MT6701 Only | Dual MT6701 |
|---|---|---|---|
| Joint-referred resolution | 0.00366°/count | 0.02197°/count | Both measurements available |
| Detects stepper missed steps | Yes, immediately | Delayed by belt compliance/backlash | Yes |
| Measures belt stretch/backlash | No | Yes, at output | Yes |
| High-bandwidth motor damping | Yes | Limited by transmission compliance | Yes |
| Detects belt slip/tooth skip | No | Cannot distinguish belt slip from motor step loss | Yes, by comparing both encoders |

### Encoder Resolution

The MT6701 provides 14-bit single-turn position resolution:

$$
\frac{360^\circ}{16384}=0.02197^\circ/\text{count}
$$

Referred to the motor through the 6:1 reduction:

$$
\frac{0.02197^\circ}{6}=0.00366^\circ/\text{count}
$$

The motor encoder therefore provides six times finer joint-referred measurement resolution.

## 4.3 Dual-Encoder Control Law

Split the feedback paths so each encoder performs the function it is physically best suited for.

### Outer Loop: Output-Shaft MT6701

Measures the true joint position:

$$
e_j=\theta_{ref}-\theta_j
$$

The outer loop uses proportional and integral tracking to eliminate steady-state output-position error despite:

- Belt stretch.
- Backlash.
- Printed-hub creep.
- Transmission compliance.

### Inner Damping and Synchronization Loop: Motor-Shaft MT6701

Uses the motor encoder for high-resolution motor velocity measurement.

Recommended feedback terms:

**Motor velocity damping:**

$$
-\frac{K_{d,m}}{N}\dot{\theta}_m
$$

**Belt-twist damping:**

$$
-K_{twist}
\left(
\frac{\dot{\theta}_m}{N}-\dot{\theta}_j
\right)
$$

### Motor Synchronization Monitoring

Define:

$$
e_{sync}=\theta_{m,cmd}-\theta_m
$$

Suggested monitoring thresholds:

| Synchronization Error | Interpretation | Action |
|---|---|---|
| $>0.9^\circ$ | Approximately half a full motor step | Torque margin may be shrinking; monitor closely |
| $>1.8^\circ$ | Approximately one full motor step | Freeze trajectory advance and initiate stall recovery or controlled stop |

These thresholds are provisional and require experimental validation.

### Real-Time Transmission Diagnostics

Define transmission twist:

$$
\Delta\theta_{twist}=
\frac{\theta_m}{6}-\theta_j
$$

**1. Elastic Twist / Virtual Load Torque Estimate**

$$
\hat{\tau}_{belt}\approx K_{trans,j}\Delta\theta_{twist}
$$

This can provide a useful collision-detection signal.

**2. Belt Tooth-Skip Detection**

One tooth on the 120T output pulley represents:

$$
\frac{360^\circ}{120}=3.0^\circ
$$

A sudden persistent jump in transmission twist of approximately 1.5° or greater, especially near multiples of 3°, may indicate:

- Belt tooth skip.
- Loose pulley hub.
- Mechanical transmission failure.

Trigger an immediate controlled stop if confirmed.

## 4.4 Crucial Hardware Wiring and Mechanical Notes

### I2C Address Conflict

Every MT6701 has a fixed I2C address:

$$
0x06
$$

Two MT6701 boards cannot share the same I2C bus using the same address.

Recommended options:

**Option 1: Separate SSI/SPI Chip Selects (Preferred)**

- Use SSI/3-wire synchronous serial.
- Separate chip-select pins: `CS_MOTOR` and `CS_JOINT`.
- Target 2–4 MHz communication.
- Avoid I2C multiplexer overhead.

**Option 2: Separate Hardware I2C Buses**

- Teensy 4.1: `Wire` and `Wire1`.
- ESP32: Two separate hardware I2C buses where supported.
- Operate at 400 kHz Fast Mode.

### Dual-Shaft NEMA 17 Check

Confirm whether the STEPPERONLINE 17HS19-2004S has a rear shaft extension.

If it is single-shaft, a motor-side MT6701 requires one of the following:

1. Swap to a dual-shaft NEMA 17.
2. Attach a diametric ring/button magnet concentrically to the exposed bottom end of the 20T motor pulley.
3. Omit the motor encoder until the mechanical arrangement is verified.

Keep the motor-side magnet away from stray motor-endbell fields.

A 3–5 mm non-magnetic PET-CF/aluminum standoff spacer may help.

---

# 5. Scaling This Control Framework to Other Joints (J2–J6)

The same plant structure and dual-loop/feedforward control architecture extends to J2–J6.

The major additional consideration is gravity torque.

J1 primarily experiences friction and inertial loading around its vertical axis. J2–J6 experience gravity-dependent loading that changes with arm configuration.

## 5.1 Full-Arm Control Parameter Summary

The following values are preliminary estimates from the Phase 2 mechanical model and transmission documentation.

| Joint | Motor / Driver | Ratio ($N$) | Arm Inertia ($J_{arm}$) | Reflected Inertia ($J_{eq,m}$) | Peak Gravity Torque ($\tau_g$) | Estimated Motor Stiffness ($K_s$) | Additional Control Requirement |
|---|---|---:|---:|---:|---:|---:|---|
| J1 (Base) | NEMA 17 / TMC2209 | 6:1 | 0.086–0.888 | 0.00240–0.02466 | 0.00 N·m | 21.5 N·m/rad | Friction FF and gain scheduling for 10× inertia swing |
| J2 (Shoulder) | NEMA 23 / DM556 | 20:1 | 0.687 | 0.00175 | 17.18 N·m | ~90–110 N·m/rad | Mandatory gravity FF, holding brake, power-loss drop protection |
| J3 (Elbow) | NEMA 23 / DM556 | 12:1 | 0.192 | 0.00136 | 8.08 N·m | ~95–115 N·m/rad | Gravity FF and remote-belt compliance compensation |
| J4 (Wrist Pitch) | NEMA 17 / TMC2209 | 12:1 | 0.0144 | 0.000108 | 1.97 N·m | 21.0 N·m/rad | Gravity FF and remote-belt backlash compensation |
| J5 (Wrist Yaw) | NEMA 17 / TMC2209 | 12:1 | 0.0139 | 0.000105 | 1.84 N·m | 21.0 N·m/rad | Orientation-dependent gravity FF |
| J6 (Tool Roll) | NEMA 11 / TMC2209 | 20:1 | 0.00154 | $4.70\times10^{-6}$ | 0.605 N·m | ~2.5–3.5 N·m/rad | Verify running torque at 100–200 RPM |

**Important motor-torque assumptions:**

- J2 and J3 NEMA 23 torque-speed curves are listed at 36 V; actual performance with the 24 V supply must be verified.
- J6 NEMA 11 running torque is not confirmed by a manufacturer torque-speed curve.
- J6 rotor inertia is approximately 22% of its modeled load inertia.
- All motor stiffness estimates require experimental validation.

## 5.2 Gravity Compensation Feedforward for J2–J6

Without gravity feedforward, the PID integrator on J2 must wind up to hold approximately:

$$
\tau_{g,2}=17.18\text{ N}\cdot\text{m}
$$

This can cause substantial downward sag during startup and direction reversals.

Add analytical gravity compensation directly to the controller.

### General Gravity Torque

For J2:

$$
\tau_{g,2}(\mathbf q)
=
g\sum_{i\geq2}m_i r_{i,x}(\mathbf q)
$$

For J3:

$$
\tau_{g,3}(\mathbf q)
=
g\sum_{i\geq3}m_i r_{i,x}^{(3)}(\mathbf q)
$$

Here, $r_{i,x}$ represents the appropriate gravitational moment arm relative to the joint axis.

### Gravity Compensation in STEP/DIR Velocity Mode

Gravity causes steady elastic deflection due to belt stretch and stepper magnetic spring deflection.

The approximate joint deflection is:

$$
\Delta\theta_g=
\frac{\tau_g}{K_{eff,j}}
$$

A gravity position-offset feedforward can be defined as:

$$
\theta_{ff,g}(\mathbf q)
=
\frac{\tau_g(\mathbf q)}{K_{eff,j}}
$$

This preloads the belt and stepper magnetic spring as the arm changes configuration.

The feedforward model should be validated experimentally and should not replace mechanical braking or power-loss protection on gravity-loaded joints.

---

# 6. Complete MATLAB Analysis, Retuning, and Nonlinear Simulation Code

Save the MATLAB script as:

```text
J1_Actual_Control_Design.m
```

The script is intended to work with the actual J1 baseline and can be adapted to other joints (J2–J6) by changing the parameter block in Section 1.

The intended analysis includes:

- Actual J1 parameter initialization.
- Motor-side equivalent inertia calculations.
- Third-order plant construction.
- Open-loop pole analysis.
- Analytical PID pole placement.
- Filtered PID implementation.
- Reference trajectory generation.
- Nonlinear Stribeck friction simulation.
- Torque and step-rate saturation.
- Closed-loop response analysis.
- Comparison of nominal and worst-case configurations.

**Note:** The MATLAB implementation should distinguish between the simplified third-order linear plant and the nonlinear physical plant. The latter must include friction, saturation, transmission compliance, and pose-dependent inertia to represent actual hardware behavior.

---

# 7. Design Validation Priorities

Before implementing the proposed controller on the physical J1, validate the assumptions that have the largest effect on stability and available torque.

| Priority | Parameter / Feature | Required Validation |
|---|---|---|
| 1 | NEMA 17 torque-speed curve | Measure or obtain dynamic torque at actual voltage, current, and operating speed |
| 2 | TMC2209 current capability | Verify actual RMS current, thermal behavior, and cooling |
| 3 | J1 output friction | Measure breakaway and running torque using a torque gauge or calibrated force measurement |
| 4 | Transmission stiffness | Measure motor-side versus output-side angular displacement under known loading |
| 5 | Arm inertia | Verify folded, extended, and loaded configurations |
| 6 | Encoder communication | Verify MT6701 sampling rate, latency, and magnetic health |
| 7 | Closed-loop bandwidth | Perform conservative bench testing and frequency-response identification |
| 8 | Safety limits | Verify following-error detection, homing, travel limits, and controlled-stop behavior |

The proposed numerical values are engineering estimates, not experimentally identified parameters. The final controller must be based on measured plant behavior rather than relying exclusively on the preliminary model.
