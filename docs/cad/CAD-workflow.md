# CAD and Structural-Validation Workflow

This is a proposed workflow, not a record of completed J1 CAD or analysis. No J1 CAD model or released drawing is currently in the repository. Select the CAD/analysis tools based on availability and the required validation; the sequence below does not depend on a particular vendor.

## 1. Establish the design inputs

Before optimization or structural analysis, document:

- The part's function, interfaces, envelope, and keep-out regions.
- Load cases from the current mass model, intended poses, payload, and motion assumptions.
- Material data for the actual printed material, process, and print orientation.
- Acceptance criteria for stress, deflection, stability, and fatigue where applicable.

The current J1 dimensions, loads, material choices, and motor/transmission selections are preliminary. Do not treat them as validated analysis inputs without confirming the assumptions.

## 2. Develop and analyze the geometry

Create a parameterized part or assembly with the real support and fastener interfaces. If topology optimization is used, treat the result as a concept that must be rebuilt into manufacturable geometry. Analyze relevant load cases and inspect stress, deflection, fastener loads, bearing support, and failure modes using suitable material properties and boundary conditions.

Printed polymers are anisotropic and can creep or fail between layers. A generic isotropic material model or a favorable-looking optimization result is not sufficient evidence for a loaded robot component.

## 3. Verify the complete assembly

Check clearances, belt and pulley alignment, bearing retention, encoder and Hall-sensor mounting, cable routing through the full 350° J1 travel, and assembly access. Model mechanical hard stops at nominal −175° and +175°, confirm their strength and clearance, and preserve a validated stopping margin for software limits. Keep the MT6701 output-position encoder separate in function from the Hall home reference.

## 4. Prototype and validate

Record the CAD revision, assumptions, calculations, analysis setup, and test results. Validate critical printed components under controlled conditions before powered operation. Do not claim a part or assembly is safe or load-rated solely because it passed a simulation.

The J1 architecture, current assumptions, and unresolved validation items are documented in [J1 design](../../Phase01-Arm/design/j1/J1-design.md) and [mechanical requirements](../../Phase01-Arm/design/requirements/mechanical-requirements.md).