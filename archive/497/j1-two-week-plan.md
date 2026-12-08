# MMAE 497: Two-Week J1 Design Plan

## Goal and scope

Use the two weeks to produce a mechanically credible, detailed J1 design and a lightweight six-joint architecture that is ready for later refinement. This is a compressed version of the semester plan in [497_plan.md](./497_plan.md), not a promise to complete every semester deliverable.

**Primary deliverable:** a J1 CAD assembly with real hardware interfaces, belt path and tensioning concept, structural load path, assembly access, and documented first-pass calculations.

**Secondary deliverable:** a simple J1–J6 skeleton showing joint axes, link lengths/offsets, joint limits, and motor/transmission envelopes. Keep J2–J6 at envelope/interface level; do not make them fabrication-ready.

Simulation is deliberately out of scope unless the primary deliverables are complete. Prefer CAD interference/clearance checks and hand calculations over spending the two weeks setting up a simulator.

## Before starting: settle the inputs

1. Confirm the course-required deliverables and review date with Professor Das.
2. Confirm the working system targets from the 497 plan: 6 DOF, 2 kg payload, approximately 500 mm reach. Record any updated constraints.
3. Use a belt-driven transmission as the current design assumption: the 497 plan and project change log support belts, but the older master blueprint still lists gear reductions. Record the selected J1 ratio and why; do not silently combine both architectures.
4. Confirm the J1 axis orientation, required rotation range, base mounting surface, J2 mounting interface, and how cables will pass through or around the base. Decide whether continuous rotation is required before selecting a cable/slip-ring arrangement.
5. Identify the actual J1 motor and its datasheet. The materials list shows NEMA 23 motors as a planned mechanical purchase, not a confirmed on-hand item. If the intended motor is unavailable, design around a clearly labeled envelope and do not invent dimensions.
6. Measure or obtain drawings for the chosen motor, bearings, shaft, pulleys, belt, fasteners, and any encoder that affects packaging.

## Ten-workday sequence

| Days | Focus | Required output |
|---|---|---|
| 1 | Gather requirements, verify inventory, photograph/measure hardware, set CAD units and coordinate conventions | Input/assumption sheet; hardware dimension table |
| 2 | Sketch J1 load path and bearing/shaft arrangement; choose a belt layout and estimate ratio | One-page concept comparison and selected architecture |
| 3 | Calculate J1 loads and establish preliminary shaft, bearing, pulley, and motor requirements | Calculation sheet with assumptions and sources |
| 4–5 | Build the J1 assembly using real hardware models or dimensioned envelopes | J1 functional CAD v1 |
| 6–7 | Design base, rotating structure, motor mount, bearing supports, J2 interface, fasteners, cable clearance | J1 structural CAD v1 |
| 8 | Check belt clearance/tensioning, assembly sequence, access, interferences, and manufacturability; revise | J1 assembly v2 and unresolved-issue list |
| 9 | Make a fast J1–J6 skeleton with axes, interfaces, rough link dimensions, limits, and component envelopes | Whole-arm architecture CAD |
| 10 | Capture key dimensions, BOM, calculations, assumptions, screenshots, and next steps | Review-ready design package and status summary |

If behind schedule, finish J1 CAD and its load/interface checks first. Reduce J2–J6 to simple envelopes. Do not spend the remaining time on simulation, cosmetic CAD, or detailed electronics.

## Bring-home checklist

The inventory below is based on the status recorded in [teensy-materials.md](../../docs/project/Overall-Project/teensy-materials.md). Re-check the physical bins before packing; a spreadsheet status is not proof that an item is at home.

The generic [Phase 1 materials checklist](../../Phase01-Arm/materials.md) still lists an older NEMA 17/A4988 mini-arm setup. Do not treat it as the J1 bill of materials; use measured hardware and the current project requirements instead.

### Bring if available and relevant to J1

- [ ] Laptop with CAD software, project files, charger, and mouse
- [ ] Notebook/sketches and the J1 requirements/dimension sheet
- [ ] Digital calipers; small ruler or tape measure
- [ ] The actual J1 NEMA 23 motor, or a dimensioned drawing/nameplate photos if it must stay in the lab
- [ ] Intended J1 bearings and any shaft/coupler/pulleys/belt prototypes already owned; record part numbers and dimensions
- [ ] A small selection of M4 screws, nuts, washers, and heat-set inserts for interface/layout checks
- [ ] Existing 608-2RS bearings only if the concept uses them; record their 8 mm bore, 22 mm OD, and 7 mm width
- [ ] A printed belt/pulley prototype or small sample of the calibrated filament, if available and useful for packaging
- [ ] Manufacturer datasheets/catalog drawings for the motor, bearings, belt, pulleys, and encoder

### Do not pack by default

- Teensy, ESP32, motor drivers, 24 V supply, E-stop, wiring kits, and soldering tools are not needed to design the mechanical J1 CAD. Bring them only if a specific mechanical packaging question requires them.
- Do not buy the planned NEMA 23, 6001 bearings, belts, pulleys, or shaft stock just to take them home. Confirm ownership, dimensions, and the design need first.

## J1 engineering checks

- Distinguish the base's **vertical yaw axis** from shoulder/elbow axes. A stationary payload's gravity moment of `m g r = 2 × 9.81 × 0.5 ≈ 9.81 N·m` applies to a horizontal axis with the payload 0.5 m from it; it is **not** the static gravity torque about a level vertical J1 axis.
- For J1, estimate required torque from rotating inertia and angular acceleration, friction, cable forces, and transmission losses. Also check the bearing/structure for the arm's overhung radial and overturning loads; motor torque alone does not size the support bearings.
- Include the moving arm's mass and inertia, not only the 2 kg payload. State assumptions and keep preliminary estimates separate from verified component ratings.
- For a belt, record pitch/profile, tooth count, center distance, wrap, ratio, belt width, tensioning method, and pulley shaft interfaces. Estimate belt tension difference from transmitted torque and pulley pitch radius, then check the belt manufacturer's rating.
- Check motor torque at the intended speed against its torque-speed curve. Do not treat a stepper's holding torque or the 3.0 N·m catalog value as available torque at speed.
- Verify bearing type and spacing, shaft support, base/J2 bolt patterns, fastener access, assembly order, cable route, rotation limits, and collision/clearance.
- Use the 2 kg / 500 mm target as an arm-level requirement. Record whether it is static or dynamic and what payload pose/configuration is intended.

## Final review checklist

- [ ] J1 assembly has a clear fixed base, rotating member, bearing/shaft support, motor mount, belt path, J2 interface, and cable route.
- [ ] Real parts use measured/datasheet dimensions; placeholders are labeled.
- [ ] Calculations show assumptions, units, and a margin/uncertainty note.
- [ ] J2–J6 skeleton has axes and interfaces sufficient to demonstrate a coherent six-joint concept.
- [ ] BOM separates on-hand, planned, and still-to-select items.
- [ ] Unresolved decisions and next prototype measurements are explicit.
- [ ] No claim of simulation or physical validation unless it was actually completed.
