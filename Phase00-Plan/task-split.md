# Phase 0 - Task Split

## Purpose

**Task responsibilities for Phase 0** (Architecture, Math, & Simulation) of the robotic arm project.  

Focus areas and collaboration points are explicit.

---

## 1. Arm Definition (Step 0.1)

**Together:** Decide DOF layout, joint types, link lengths, joint limits

| Task                                       | Zach (DS) | Nicholas (MechE) |
| ------------------------------------------ | --------- | ---------------- |
| Document coordinate frames and assumptions | Yes | -                |
| Define variable names                      | Yes | -                |
| Sketch arm concepts                        | -         | Yes |
| Assess feasibility and torque directions   | -         | Yes |
| Discuss DOF layout and motions             | Yes | Yes |

---

## 2. Coordinate Frames & Math (Step 0.2)

| Task                                               | Zach (DS) | Nicholas (MechE) |
| -------------------------------------------------- | --------- | ---------------- |
| Implement FK in Python                             | Yes | -                |
| Derive FK on paper                                 | -         | Yes |
| Compare Python vs paper FK                         | Yes | Yes |
| Verify axes, rotations, and physical interpretation | -       | Yes |

---

## 3. Simulation (Step 0.3)

| Task                                     | Zach (DS) | Nicholas (MechE) |
| ---------------------------------------- | --------- | ---------------- |
| Build 2D/3D visualization                | Yes | -                |
| Animate motion between poses             | Yes | -                |
| Validate link lengths and motion realism | -         | Yes |
| Suggest mechanical adjustments           | -         | Yes |
| Iterate math ↔ visualization ↔ realism   | Yes | Yes |

---

## 4. Data Schema (Step 0.4)

| Task                                                | Zach (DS) | Nicholas (MechE) |
| --------------------------------------------------- | --------- | ---------------- |
| Define telemetry fields for logging                 | Yes | Yes |
| Identify ML and plotting requirements               | Yes | -                |
| Verify physically measurable quantities            | -         | Yes |
| Balance nice-to-have vs feasible logging           | Yes | Yes |

---

## 5. Inverse Kinematics (Step 0.5)

| Task                                                    | Zach (DS) | Nicholas (MechE) |
| ------------------------------------------------------- | --------- | ---------------- |
| Implement numerical IK in Python                        | Yes | -                |
| Check joint limits, singularities, and pose feasibility | -        | Yes |
| Tune step sizes, constraints, and failure handling      | Yes | Yes |

---

## 6. Metrics & Plots (Step 0.6)

| Task                                         | Zach (DS) | Nicholas (MechE) |
| -------------------------------------------- | --------- | ---------------- |
| Generate plots (joint angles, errors, etc.)  | Yes | -                |
| Automatically save results                   | Yes | -                |
| Interpret plots for realism and oscillations | -         | Yes |
| Discuss and refine plots                     | Yes | Yes |

---

## 7. Phase 0 Deliverables (Step 0.7)

| Task                                                             | Zach (DS) | Nicholas (MechE) |
| ---------------------------------------------------------------- | --------- | ---------------- |
| Prepare README documenting problem, arm design, plots            | Yes | Yes |
| Prepare demo script: target → motion → visualization             | Yes | Yes |
| Ensure deliverables show validated design, FK/IK, and simulation | Yes | Yes |

---

## Guiding Principle

> Phase 0 tasks are split by expertise but always involve collaboration at key interaction points.  
> **Zach** leads data, code, plots, and simulation.  
> **Nicholas** leads mechanical feasibility, sketches, and physical validation.
