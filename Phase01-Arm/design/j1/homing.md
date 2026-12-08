#### Home Reference Sensor

A non-contact Hall-effect sensor is the current J1 homing reference, replacing the previously considered mechanical microswitch. It avoids a contacting switch actuator, subject to verified sensor/magnet clearance throughout the intended travel.

The proposed arrangement consists of:
* A small permanent magnet embedded in the rotating J1 platform.
* A stationary Hall-effect sensor mounted to the J1 housing.
* A printed sensor bracket to maintain proper alignment and spacing.
* Software to detect the magnet passing the sensor and establish the home reference.

During the homing sequence, J1 will rotate slowly until the Hall sensor detects the reference magnet. The controller will then establish the home position and track subsequent angular movement using the MT6701 output encoder.

The Hall sensor itself does not impose a mechanical travel limit or require a retractable switch actuator. Sensor/magnet clearance and cable routing must still be checked over the full intended travel; non-contact sensing does not establish that 540-degree motion is safe.

**Design considerations:**
* Position the magnet and Hall sensor for reliable detection.
* Secure the magnet against movement during rotation.
* Protect the sensor and wiring within the housing.
* Account for the repeated magnet detection every $360^\circ$ when tracking multi-turn position.
* Perform homing after startup if the joint may have moved while unpowered.

**Design decision:** Use a Hall-effect sensor and rotating reference magnet for non-contact J1 homing, while retaining the MT6701 as the primary output-position encoder.

## Electrical and Mechanical Verification

The candidate HiLetgo 3144E/A3144 module listing is labeled 5 V. The actual board output stage, pull-up arrangement, polarity, and pinout are not verified. Do not connect its output directly to a 3.3 V controller input until the module circuit and output voltage are checked. Document and use a 3.3 V-safe interface. The active electrical polarity must remain configurable until bench-verified; no J1 GPIO pin is assigned.

The Hall home magnet is separate from the MT6701 encoder magnet. Keep the two sensor arrangements from interfering, and verify magnet type, alignment, air gap, mounting retention, breakout-board interface, and supply requirements. Confirm the Hall sensor and magnet cannot touch or obstruct rotation. Cable routing must still be validated through the intended 540-degree range.

## Homing Sequence and Failure Behavior

1. Validate configuration, encoder readings, motion permission, and the filtered Hall input.
2. If the sensor is already stably active at startup, stop and back away within a bounded distance until the inactive state and required clearance are confirmed.
3. Otherwise search toward the reference at a configurable safe speed, bounded by total travel and timeout.
4. On a debounced Hall transition, request a controlled stop. Re-approach slowly after a bounded back-off if repeatability tests confirm that sequence.
5. At the re-approach event, stop and capture the MT6701 output angle as the reference; report homing success only after the stop is confirmed.
6. Fail explicitly on a missed reference, stuck-active input, excessive back-off, timeout, invalid/discontinuous encoder readings, or E-stop/watchdog interruption. Do not enable software travel limits without a valid reference.

A disconnected sensor may be indistinguishable from a missed event unless the electrical interface supports line supervision. Test disconnected and stuck-level behavior on the actual interface. A Hall reference is not a two-direction limit system, hard stop, E-stop, or cable-winding protection.

## Multi-Turn Limitation

A single magnet produces one reference event per revolution. The MT6701 reports single-turn angle; if J1 moves while power is off, the controller cannot infer the absolute multi-turn branch from one Hall event and that angle alone in all startup positions. A safe known startup region and homing direction, a unique multi-turn reference, or another absolute multi-turn source is required before unrestricted 540-degree travel can be enforced. This design decision remains open.

## Implementation Status

The repository includes a hardware-independent C++ homing state machine and unit tests in `src/robot_control`. It is not connected to a GPIO, motor driver, MT6701 interface, E-stop, or watchdog hardware. The current ROS2 node is not a J1 motion controller. Software tests do not establish electrical compatibility, sensor repeatability, stopping distance, cable safety, or hardware homing behavior; those require bench and mechanical tests.