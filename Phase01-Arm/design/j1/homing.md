# J1 Homing and Travel Limits

## Selected Architecture

* **Primary home reference:** A stationary Hall-effect sensor detects a separate permanent magnet attached to the rotating J1 platform.
* **Angular position:** A coaxial MT6701 measures the J1 output angle throughout operation. Its encoder magnet is separate from the Hall home magnet.
* **Mechanical travel protection:** Positive mechanical hard stops on the stationary base and rotating platform limit J1 to 350 degrees total travel, nominally from −175° to +175° relative to calibrated home.
* **Startup:** Rehome after power loss before enabling normal motion.

The Hall sensor establishes home; it is not a travel limit, hard stop, E-stop, or cable-winding safeguard. Mechanical stops provide independent overtravel protection. Software travel limits must be set inside the hard-stop contact points by enough margin for stopping distance, tolerances, and compliance.

The 350-degree range is less than one full revolution. Therefore, a single-turn encoder angle maps to at most one position within the permitted mechanical range once the calibrated home offset is known. The controller must still unwrap the MT6701's 0°/360° transition between samples, invalidate position tracking if continuity is lost, and rehome after power loss.

## Mechanical and Sensor Design

The proposed arrangement consists of:
* A small permanent magnet secured to the rotating J1 platform.
* A stationary Hall-effect sensor mounted to the J1 housing.
* A rigid sensor bracket with adjustment for alignment and gap.
* Separate positive hard-stop features on the base and rotating platform, positioned for the nominal −175° and +175° endpoints.

The hard stops must remain clear of the Hall sensor, magnets, encoder, belt, and wiring throughout travel. Design the stops and their attachments for the credible overtravel load; do not use them as routine motion endpoints. The exact stop geometry, strength, and operating margin require CAD analysis and physical validation.

Hall repeatability depends on magnet orientation, sensor-to-magnet gap, switching threshold, approach direction, and mounting stiffness. Calibrate the reference and verify repeatability experimentally; a Hall sensor is not inherently more accurate than a microswitch.

The candidate HiLetgo 3144E/A3144 module listing is labeled 5 V. Its output stage, pull-up arrangement, polarity, and pinout are not verified. Do not connect its output directly to a 3.3 V controller input until its circuit and output levels are checked and a 3.3 V-safe interface is documented. Keep active polarity configurable until bench-verified; no J1 GPIO pin is assigned.

The Hall home magnet is separate from the MT6701 encoder magnet. Verify magnet type, alignment, air gap, mounting retention, breakout-board interface, and supply requirements. Confirm the magnet and sensor cannot touch or obstruct rotation, and route cables safely through the full 350-degree range.

## Homing Sequence and Failure Behavior

1. Start in `UNHOMED`; validate configuration, encoder readings, motion permission, and the filtered Hall input.
2. Use the MT6701 reading and stored calibrated home offset to estimate the startup position within the sub-360° range, then select a homing direction that reaches the Hall reference without crossing the nearer hard stop. Bound the search by the available safe path and timeout. On first commissioning, begin from a verified safe position; if the controller cannot establish a safe direction, do not move blindly.
3. On a debounced Hall detection, request a controlled stop.
4. Back away until the Hall sensor releases and the configured clearance is reached.
5. Approach the reference again at a slower speed. On detection, stop and capture the MT6701 output angle as the calibrated home reference.
6. Report `HOMED` only after the controlled stop is confirmed. Enable software travel limits only after this valid reference is established.
7. Fail explicitly on a missed reference, stuck-active input, excessive back-off, timeout, invalid or discontinuous encoder readings, or E-stop/watchdog interruption.

If the sensor is already stably active at startup, first back away within a bounded distance, confirm release and clearance, then perform the slow approach. The configured homing travel budget must not exceed 350° and must be further limited to the safe path from the startup position. A global travel cap alone does not guarantee clearance from a hard stop.

A disconnected sensor may be indistinguishable from a missed event unless the electrical interface supports line supervision. Test disconnected and stuck-level behavior on the actual interface. Keep the E-stop and watchdog independent of the Hall input.

## Encoder Wrapping and Travel Range

The MT6701 provides single-turn angle. The position tracker must use the shortest signed angular delta between consecutive samples so a transition such as 359° to 1° is treated as +2°, not −358°. Reject implausible sample-to-sample jumps and require rehoming after tracking continuity is lost.

Because the hard stops restrict total travel to less than 360°, the joint cannot encounter a second equivalent Hall reference during permitted motion. After power loss, rehome before normal motion; the hard stops remain the independent physical protection if software or sensing fails.

## Implementation Status

The repository includes a hardware-independent C++ homing state machine and unit tests in `src/robot_control`. It rejects homing travel budgets above 350° but does not choose a safe startup direction from the calibrated encoder offset. It is not connected to a GPIO, motor driver, MT6701 interface, E-stop, or watchdog hardware. The current ROS 2 node is not a J1 motion controller. Software tests do not establish electrical compatibility, Hall repeatability, stopping distance, stop strength, cable safety, or hardware homing behavior; those require bench and mechanical tests.
