## Phase 1 - Materials Checklist

> **Legacy checklist:** This is an early mini-arm parts list, not the current J1 bill of materials or the approved full-arm allocation. See the [current J1 design](design/j1/J1-design.md) and [project materials plan](../docs/project/Overall-Project/materials.md) for the preliminary design direction and unresolved selections.

### Required

#### Actuation
- [ ] 3× NEMA 17 stepper motors  
- [ ] 3× stepper motor drivers (A4988 / DRV8825)  
- [ ] Driver heat sinks  

#### Control & Power
- [ ] Arduino Mega / Uno or ESP32  
- [ ] 12–24V DC power supply (5–10A)  
- [ ] USB cable  
- [ ] Breadboards  
- [ ] Jumper wires  

#### Mechanical
- [ ] 3D-printed or aluminum arm links  
- [ ] Base plate (rigid)  
- [ ] Bearings / bushings  
- [ ] Shaft couplers  
- [ ] Screws, nuts, washers  

#### Transmission
- [ ] GT2 belts + pulleys **or**  
- [ ] Spur gears  

#### Safety & Referencing
- [ ] J1 A3144 Hall-effect sensor and separate 5 mm diameter x 3 mm thick neodymium rotating reference magnet
- [ ] Adjustable Hall sensor mount; nominal 3 mm magnet-to-sensor gap and measured switching point
- [ ] Verified 3.3 V-safe Hall input interface: 5 V sensor supply with pull-up to 3.3 V; breakout module pull-up must not go to 5 V
- [ ] Separate limit/reference hardware for other joints only if their designs require it

#### Tools
- [ ] Digital calipers  
- [ ] Multimeter  
- [ ] Hex keys / screwdrivers  
- [ ] Wire cutters  

#### Software
- [ ] Python + PySerial  
- [ ] Firmware IDE  
- [ ] GitHub repo  

---

### Optional (but Helpful)
- [ ] Cable management (zip ties, sleeves)  
- [ ] Enclosure for electronics  
- [ ] Oscilloscope (if available)  
