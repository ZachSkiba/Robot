# Robot Design & Software Architecture Notes

## Mechanical Design
- Use **pulleys and belts** for all joints **except the gripper**.  
- The **gripper** uses a **worm drive** (self-locking).

---

## Software / OS Architecture
- **Windows**: Host OS, hardware owner, and CAD workstation.  
- **Ubuntu (WSL2)**: Robotics workstation, runs all control and trajectory software.  
- **WSL2 Usage**: Run **control software** inside WSL2.  
- **Windows Usage**: Handles **hardware connection**, USB stack, and CAD.

---

## How a Command Actually Moves the Robot

1. **Python (WSL2)** computes a trajectory segment.  
2. Python **serializes the segment** into a binary packet.  
3. The packet crosses the **WSL → Windows boundary**.  
4. **Windows USB stack** sends the packet to the Teensy.  
5. **Teensy** validates, buffers, and executes the motion autonomously.

---

## Latency Impact
- Step 3 (crossing WSL → Windows) adds roughly **0.1–0.3 ms**.  
- Completely invisible to the control loop due to **buffering**.  
- The motor and Teensy **never know WSL exists**.

---

## Hardware Updates
- New motor drives and components added to the **materials list**.
- New encoders are better

---

## J1 Hall-Effect Homing

J1 uses a non-contact home reference: the Hall sensor is fixed to the stationary housing and a separate reference magnet is attached to the rotating platform. The MT6701 measures output angle; its encoder magnet is separate from the Hall reference magnet. Rehome after power loss.

Mechanical hard stops constrain total travel to 350 degrees, nominally −175 to +175 degrees from calibrated home. Set software travel limits inboard of stop contact by a validated stopping-distance and tolerance margin. The Hall event establishes home only; it is not a travel limit, hard stop, cable-winding safeguard, or E-stop.

Use a bounded two-pass homing sequence: select a safe direction from the MT6701 angle and stored calibrated home offset, search at safe speed, stop on a debounced Hall detection, back off until release and clearance, approach slowly, and capture the MT6701 angle only after the stop is confirmed. Report failure explicitly on an unsafe path, missed/stuck signal, timeout, invalid or discontinuous encoder, or motion interruption. Calibrate Hall repeatability; a Hall sensor is not inherently more accurate than a microswitch.

The 350-degree travel envelope is less than one revolution, so no additional multi-turn absolute sensor is required once the calibrated home offset is established and encoder continuity is maintained. Handle the MT6701's 0°/360° transition when tracking. Validate hard-stop strength, stopping margin, and cable routing across the full range.

The HiLetgo 3144E/A3144 module listing is labeled 5 V, but its output stage, pull-up, polarity, and pinout are not verified. Do not connect it directly to a 3.3 V controller input until its actual circuit is checked and a 3.3 V-safe interface is selected. No J1 GPIO pin is assigned. The repository's software homing component is not connected to active J1 firmware or hardware.
