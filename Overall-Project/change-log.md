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

J1 uses a non-contact home reference: the Hall sensor is fixed to the stationary housing and a separate reference magnet is attached to the rotating platform. The MT6701 remains the primary output-position encoder; its encoder magnet is separate from the Hall reference magnet.

The Hall event establishes home only. It is not a two-direction travel limit, hard stop, cable-winding safeguard, or E-stop. Software travel limits are separate and must remain disabled until a valid reference and the correct multi-turn branch are known.

The preliminary homing sequence uses a bounded search at configurable safe speed, stable input filtering, a controlled stop, and a bounded back-off/slow re-approach when repeatability testing supports it. Capture the MT6701 output angle at the reference and report failure explicitly on a missed/stuck signal, timeout, invalid encoder, or motion interruption.

A single magnet produces an event every 360 degrees. With a 540-degree travel target and possible motion while power is off, one Hall event and a single-turn angle cannot identify the correct multi-turn branch from every arbitrary startup position. A safe known startup region/route, unique multi-turn reference, or other absolute multi-turn information is still required. Validate cable routing for the complete travel range.

The HiLetgo 3144E/A3144 module listing is labeled 5 V, but its output stage, pull-up, polarity, and pinout are not verified. Do not connect it directly to a 3.3 V controller input until its actual circuit is checked and a 3.3 V-safe interface is selected. No J1 GPIO pin is assigned. The repository's software homing component is not connected to active J1 firmware or hardware.
