# 6-DOF Robotic Arm Platform

## Overview
This folder contains system-level planning for a 6-DOF robotic arm. The project is early-stage: the root [README](../../../README.md) is the source of truth for implementation status, and planned safety behavior has not been validated on hardware.

The intended architecture separates high-level planning on a PC from motion execution on an embedded controller. This architecture and its safety behavior are design goals, not current runtime guarantees.

The intent is not just to make motors move, but to create a scalable engineering system that enforces **ME/DS parity**-where mechanical limits and data science verification hold equal authority.

---

## High-Level Objectives
- **Safety Validation:** Define and verify responses to motion-limit, thermal, communication, and hardware faults before powered operation.
- **Split-Brain Control:** Decouple the "Brain" (Python Strategy) from the "Reflex" (Teensy Real-Time Execution).
- **Hardware-in-the-Loop (HIL):** Validate the "Vertical Stack" via gated Mini-Projects before full assembly.
- **Data-Driven Governance:** Log all motion data to specific schemas; ME cannot increase speed/load unless DS verifies the data proves it is safe.
- **Resume-Grade Artifacts:** Produce reusable libraries, distinct engineering gates, and quantitative performance reports.

---

## Guiding Principles
- **Safety Dominance:** Hardware E-stop and firmware watchdog behavior are required design goals; implementation and validation remain outstanding.
- **Data Before Motion:** We do not move until we can measure. Every motion is an experiment.
- **ME/DS Parity:** Mechanical feasibility and Data Science truth are equal partners.
- **Fail Fast, Fail Cheap:** Validate critical risks (I²C noise, jitter, heat) in Mini-Projects first.
- **Modularity:** Hardware and software are designed to scale from 1 axis to 6 axes without rewriting core logic.

---

## Project Scope (High Level)

### In Scope
- **6-DOF Mechanics (preliminary):** Current mechanical design work is focused on J1. The wider motor allocation and belt-drive concepts remain unvalidated.
- **Embedded Architecture (planned):** Teensy 4.1 motion controller, with an ESP32-C3 telemetry bridge as a possible separate subsystem. The current repository does not contain these integrated firmware environments.
- **Telemetry Pipeline:** Real-time logging of position, velocity, and error metrics via Wi-Fi/USB.
- **Teleoperation:** Human-in-the-loop control via PS5 controller for data collection.
- **Safety Architecture (planned):** E-stop, watchdog, and heartbeat behavior require detailed design and hardware validation.

### Out of Scope (for now)
- Full humanoid manipulation
- Real-time mobile autonomy
- Computer Vision (until Phase 5+)

---

## Current Status

The current state of embedded bring-up, mechanical design, and integration is tracked in the root [README](../../../README.md). J1 CAD, assembly, and hardware integration have not begun. The [system architecture](system-architecture.md) describes design intent and open decisions; it is not an implementation specification.

---

## Roles & Collaboration Philosophy
This project uses a **"Tension Model"** for collaboration:

- **Mechanical Engineering (ME):** Owns Feasibility. Responsible for wiring, CAD, firmware, and physical safety. Can stop the project if hardware is at risk.
- **Data Science (DS):** Owns Truth. Responsible for logging, signal analysis, and acceptance testing. Has blocking power if data shows instability.

The goal is shared system ownership through explicit contracts, not task silos.

---

## What Makes This Project Valuable
- Demonstrates Systems Engineering and Cyber-Physical design.
- Shows progression from Theory → HIL Validation → Production Hardware.
- Produces artifacts interviewers can reason about:
  - Architecture Diagrams (Split-Brain)
  - Quantitative Performance Reports
  - Safety Analysis Documents

---

## Numeric Targets

Values such as heartbeat timing, driver decoupling, motion limits, and power budget in planning documents are provisional unless explicitly verified against selected hardware and validated tests. Do not treat a capacitor value or heartbeat interval as a released design constraint.
