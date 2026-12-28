# SWEXAI — Stepper Motor Sizing and Variant Allocation

**Document:** SWEXAI-MOTION-ANALYSIS-001 · **Revision:** 0.1 · **Date:** 2026-12-25  
**Status:** Preliminary motor-sizing analysis; final V1 motor **not yet selected**

## 1. Agreed allocation

**Use the existing STEPPERONLINE NEMA23 23HS32-4004S with the TB6600 for current electrical bench commissioning.** It is already wired and its unpowered PCB / driver wiring tests have been documented. **Do not assume it is the intended production motor for the standalone/home-use variant.**

For the finished standalone V1, **evaluate a smaller NEMA17**, with STEPPERONLINE 17HS19-2004S1 (nominal 0.59 N·m holding torque, 2 A/phase) as a **candidate rather than an approved purchase**. Keep the NEMA23 available for the industrial V2 design; actual industrial motor sizing also remains to be demonstrated.

| Item | Bench commissioning (current) | Standalone/home-use V1 (candidate) | Industrial V2 (candidate) |
|---|---|---|---|
| Stepper | Existing 23HS32-4004S NEMA23 | NEMA17, candidate 17HS19-2004S1 | Existing NEMA23, subject to load sizing |
| Rated phase current | 4 A per motor label | 2 A nominal candidate | 4 A nominal existing motor |
| Holding torque | 2.4 N·m motor label | 0.59 N·m candidate | 2.4 N·m existing motor |
| Driver | Existing TB6600 (operator DIP setting 3.0 A) | Appropriate lower-current STEP/DIR driver, TBD | TB6600 or other suitably rated driver |
| Mechanical integration | Motor separate from dispensing assembly | New motor mounting/pulley; keep dispense shaft if feasible | Industrial mechanical design TBD |
| Status | Wired and electrically checked; **motor power OFF; no rotation yet** | Preliminary candidate, sizing required | Reuse candidate; sizing required |

**Important:** NEMA17 and NEMA23 describe frame sizes, not guaranteed torque. A 0.59 N·m **holding** rating cannot be interpreted as available running torque at dispensing speed.

## 2. V1 mechanical / motion context

- Stationary Ø300 mm baking plate.
- Approx. 160 mm hollow stainless dispensing arm with seven downward-facing nozzles.
- Hollow Ø12 mm OD / Ø8 mm ID rotating shaft, two 6001-2RS bearings.
- Gravity-fed batter; no dispensing pump in the current concept.
- 1:1 timing belt drive provisionally; limited reversible rotation.
- Target around 5 seconds per injera, which **is not equivalent** to a fully specified speed/acceleration profile.
- Axis A theta rotates the dispensing arm; Axis B radial/transfer is not required on the single-plate standalone version.

## 3. Illustrative inertia and acceleration calculation (NOT validated load model)

Assume, **only for a quick sizing example**, effective rotating mass `m = 0.40 kg` approximated as a uniform radial rod of length `L = 0.16 m` rotating about one end, neglecting shaft, pulleys, nozzle hardware, hoses, bearing and batter dynamics.

`J = m L² / 3 = 0.40 × 0.16² / 3 ≈ 0.00341 kg·m²`.

For acceleration from 0 to `60 rpm = 2π rad/s` in `0.5 s`:

`α ≈ 12.57 rad/s²`; inertial acceleration torque `T = Jα ≈ 0.0429 N·m`.

**Interpretation:** This example is small relative to 2.4 N·m rated holding torque of the present motor. It **does not** prove a smaller motor adequate: actual arm inertia distribution, belt losses, shaft friction, flexible-hose restoring torque, fluid loads, reversing motion and motor dynamic torque may dominate. The assumed 0.40 kg and 60 rpm/0.5 s are illustrative only.

## 4. Why NEMA17 is worth evaluating for standalone V1

Potential benefits: smaller footprint, lower rotating-machine assembly mass, lower nominal phase current, potential reductions in cost, enclosure volume, noise, and thermal management. None of these are guaranteed without a complete motor/driver comparison at the same duty cycle.

A candidate 17HS19-2004S1 is approximately 42 × 42 × 48 mm, 0.59 N·m holding torque, 2 A/phase and ~390 g, while existing 23HS32-4004S is approximately 57 × 57 × 82 mm, 2.4 N·m holding torque, 4 A/phase and ~1.2 kg (catalog / motor label values subject to final datasheet review). Candidate shaft diameters may differ (e.g. ~5 mm versus existing 8 mm); a new pulley and motor bracket may be needed. The Ø12 mm dispensing shaft and bearings can potentially be retained.

**Driver compatibility:** Do not connect a 2 A-rated NEMA17 to the TB6600 at its existing 3.0 A setting. Reconfigure/validate current limiting first, or select a suitable lower-current driver with the required STEP/DIR voltage/current and operating protections.

## 5. Required inputs and decision gates for V1 motor selection

1. Measure or calculate complete rotating mass distribution and inertia (arm, fittings, batter, hub, pulley and effective shaft).
2. Quantify static and dynamic hose restoring torque over full allowed travel; include variations in hose routing and product viscosity.
3. Establish target theta speed, acceleration/deceleration, reversals, duty cycle, accuracy and expected battery/plate cycle time.
4. Calculate required motor torque through transmission including mechanical efficiency and worst-case losses.
5. Check candidate **speed–torque curve** at the chosen drive voltage/current and microstepping, with engineering margin.
6. Assess heat, noise, resonance, stall behavior, repeatability, and shaft/pulley/bracket/guard compatibility.
7. Validate under worst-case loaded motion and temperature conditions before final procurement or production designation.

The candidate holding torque is only an initial screening figure; no final NEMA17 purchase is authorized by this analysis.

## 6. Bench commissioning plan — NEMA23 retained

The present hardware is useful to demonstrate and characterize the STM32 → ULN2803 → TB6600 → NEMA23 control chain without redesigning wiring prematurely. Preserve existing validated signal mappings, TB6600 microstep DIP settings and records.

**Current hold point:** Motor is not energized; firmware `FAULT_ESTOP` remains latched; independent hardware stopping/energy removal and protected field E-stop functional tests are not yet completed. Do **not** disable/bypass the firmware interlock to force motor motion. Secure the bench motor before operation; verify control input and enable behavior and an appropriate stopping mechanism before any authorized power-up.

See [Rev 0.1 Verification Records](../../products/standalone/verification/rev0.1/README.md) and [Standalone / Industrial Safety Architecture](../../products/standalone/safety/risk_assessment.md).

## 7. Decision references

- [ADR-004 — Motor allocation by variant](../../adr/ADR-004.md)
- [System architecture](../architecture.md)

**Decision summary:** **NEMA23 now for bench commissioning. NEMA17 for V1 sizing evaluation. Existing NEMA23 reserved as a V2 development candidate.**
