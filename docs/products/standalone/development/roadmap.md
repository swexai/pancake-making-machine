# Standalone V1 — Development and verification roadmap

**Document:** SWEXAI-V1-ROADMAP-001 | **Rev:** 0.2 | **Date:** 2026-12-29  
**Status:** Agreed development and procurement sequence; engineering acceptance pending.  
**Scope:** Standalone V1 development, SWEXAI-CTRL Rev 0.1, NUCLEO-F446RE, NEMA23/TB6600 bench hardware.

## 1. Strategy

Verify the basic system before investing in the permanent development cabinet. Reduce technical uncertainty through incremental integration, testable subsystem boundaries and regression testing. Keep the cabinet design Rev 0.3 as a planning baseline; adapt the enclosure and terminal layout to verified hardware before ordering.

**Current position:** Stage 1. **Motor and heater power OFF.** No bypass of FAULT_ESTOP. This roadmap is a sequencing decision, not a verification result, purchase order, or release approval.

```text
Stage 1  Basic electrical verification on secure temporary bench
   |
   +--> Protection / independent stopping / restart gate
   |    (mandatory before powered motion)
   v
Stage 2  Minimum functional system: motion, homing, RTD, faults
   |
   +--> Regression and evidence review
   v
GATE P1  Basic system verification passed -> cabinet procurement
   |
   v
Stage 3  Cabinet procurement and permanent wiring integration
   |
   v
Stage 4  Integrated bench verification / regression
   |
   v
Stage 5  Mechanical and thermal integration (separate safety gates)
```

## 2. Stages and deliverables

| Stage | Objective / activities | Exit evidence | Current status |
|---|---|---|---|
| 1 — Basic hardware | Identify actual configuration; PCB rail checks; STM32 console; digital input/output electrical checks; MAX31865 SPI; complete Circuit C; qualify branch protection and independent stopping | Reviewed electrical test records; safe temporary mounting; stop/reset and driver-interface prerequisites established before powered motion | Active; partial evidence; motor blocked |
| 2 — Minimum functional system | After motion gate: controlled motor rotation, speed and position; proximity homing; real PT100 measurements; fault handling and regression | P1 checklist below completed and reviewed | Pending; motion blocked |
| 3 — Cabinet integration | Confirm actual footprints, heat/clearance, terminal schedule, compatible accessories and budget; order and install cabinet and permanent LV wiring | Updated wiring/assembly baseline and unpowered inspection | Deferred until P1 |
| 4 — Integrated verification | Repeat required electrical, safety, motion and sensor tests after rewiring; inspect bonding, strain relief, routing, thermal conditions and unintended motion | Reviewed integrated test records; open deviations dispositioned | Pending |
| 5 — Mechanical and thermal integration | Integrate stationary plate, dispensing arm, belt and gravity-fed batter delivery; design/verify heater and independent high-limit protection separately | Mechanical and thermal verification, risk review and subsequent release evidence | Future |

## 3. Stage 1 — current verification and motion gate

| Area | Evidence/disposition at roadmap creation |
|---|---|
| STM32 console / logic rails | Initial checks recorded |
| PCB 24 V distribution and 5 V regulation | Initial checks recorded; protection and assembly reconciliation remain open |
| STEP/DIR/ENA and ULN2803 | Partial electrical diagnostics; loaded compatibility and PWM waveform/configuration open |
| E-stop NC contact and J2 monitoring | Unpowered evidence recorded; powered transfer and firmware response remain open |
| A/B independent stopping, fuse/switch/relay, suppression and reset | K1 LC1D12BL purchased, S3 assembly owned, integrated D1; ratings, fault coordination and safe restart unresolved (see inventory and schematics) |
| MAX31865 | SPI register test recorded; real RTD test pending |
| Powered motor, proximity homing and PT100 | Pending; motor power blocked |

Refer to the [commissioning status](commissioning.md), [reference schematics](reference_schematics.md), and [verification records](../verification/rev0.1/README.md) for controlled detail. Do not copy roadmap status into a test log as a PASS.

Before applying motor power, complete the prerequisites in VTP sections 6A and 10: actual circuit and input compatibility, protected supply, independent stop and restart behavior (including stuck reset/welded-contact limitations), E-stop monitoring, PWM/ENA behavior, physical restraint/guarding, and approved first-motion procedure. Perform disconnected-driver relay tests BC-B01…B11 as appropriate; known unsafe outcomes require resolution, not acceptance by repeating the test. A secure temporary bench must provide appropriate guarding, mounting, insulation, strain relief and safe access; if it cannot, procure the necessary protection or enclosure earlier. No energized loose-wiring experiments are authorized.

## 4. Gate P1 — Basic system verification passed

P1 is a **procurement milestone**, not a product safety approval. Define quantitative test tolerances, operating ranges and repetition counts in the applicable test procedures before execution. Use the actual hardware/firmware configuration, not simulation values, as physical evidence.

| ID | Required demonstration | Acceptance principle |
|---|---|---|
| P1-01 | Power-up and rails | Required rails in specified limits, predictable initialization, verified domain separation/backfeed assessment |
| P1-02 | Independent stop and protection | Approved bench stop architecture interrupts motor energy as required; ratings and protection coordinated; stopping performance and relevant failures addressed |
| P1-03 | Reset and restart | No unintended movement after reset, E-stop release or supply restoration; separate deliberate start |
| P1-04 | Motor rotation | Controlled clockwise/counterclockwise response, no unexpected motion, correct driver setting and recorded behavior |
| P1-05 | Speed control | Repeatable operation at multiple commanded speeds within specified tolerances |
| P1-06 | Position control | Repeatable actual angular displacement versus commanded displacement within defined tolerance; do not treat step count alone as measured position |
| P1-07 | Homing | Actual proximity sensor signal and repeatable reference acquisition under safe motion limits |
| P1-08 | Temperature measurement | Real three-wire PT100 at J18, plausible and reference-checked measurements, relevant sensor fault behavior |
| P1-09 | Fault handling | Expected inhibits, fault reporting and controlled recovery, including supply/sensor loss as applicable; no safety bypass |
| P1-10 | Regression | Required previously passed tests repeated successfully against the current baseline |

**Gate rule:** Required tests PASS with reviewed evidence, blocking deviations resolved, and reviewer/owner decision recorded. Until then cabinet procurement remains deferred. Missing instruments or unresolved criteria are blockers, not grounds for claiming a pass. Heater power and complete machine operation are outside P1.

Record the test ID, hardware and firmware revision, configuration, instrument, expected and actual result, date, tester, and deviations in the [verification plan/log/report](../verification/rev0.1/README.md). Extend test procedures and logs when needed; this roadmap is not a duplicate result log.

## 5. Procurement policy

| Acquire before powered verification, if required | Defer until P1 passes |
|---|---|
| Qualified independent stopping and protection components, reset hardware, coil suppression, suitable connectors and wiring, safe temporary mounting/guarding, essential test instruments or adapters and required sensors | Permanent cabinet and mounting plate, DIN rails, ducts, X1–X7 feed-through terminals, X8 knife-disconnects, cabinet glands, permanent harnesses and associated mounting/marking accessories |

The door-mounted diagnostic display and optional status indicators are deferred beyond the initial cabinet revision. PC console remains the primary interface. No additional per-wire switches.

Before ordering permanent hardware, revisit [bench setup Rev 0.3](bench_setup.md), confirm component selection/fit and wiring allocation (including future sensor and actuator terminals), and compare total cost including compatible accessories. Do not defer safety-critical items just to meet the procurement sequence.

## 6. Integration and regression

Stage 4 repeats applicable verification after installation, since rewiring can introduce new faults. Include power-up, A/B stop/reset/restart, Circuit C, motion, homing, PT100, faults, wire identification, connection security, routing/EMC and temperature/clearance checks. Maintain traceability to evidence; document regression failures and resolve them before proceeding.

Stage 5 requires a separate mechanical risk assessment and reviewed thermal/electrical design. No mains/heater work is authorized by this roadmap. A passed P1 or Stage 4 is not a production release.

## 7. References

- [Development portal](README.md)
- [Commissioning plan and status](commissioning.md)
- [Bench setup and cabinet design](bench_setup.md)
- [Reference schematics A/B and Circuit C status](reference_schematics.md)
- [Authoritative verification records](../verification/rev0.1/README.md)
- [Standalone safety documentation](../safety/README.md)

**Next action:** Qualify the protection and independent stopping components, complete safe temporary A/B and C verification, then progress through P1. No test result or hardware approval is changed by publishing this roadmap.

## 8. Stage-limited restart redesign deferral — DEV-001

Owner defers production monitored-reset implementation during controlled development. See [ADR-007 / DEV-001](adr/ADR-007.md#dev-001--stage-limited-deferral-of-rst-01-implementation-2026-12-29). BC-B10 remains FAIL, RST-01 remains OPEN. Stage 1 unpowered and harmless-load work may progress with applicable safeguards; any later guarded uncoupled motor test needs a separate reviewed risk assessment and pre-power gate. P1-02/P1-03 and procurement gate unchanged; no motor, coupling, heater or product release is granted by the deferral. Resolve production restart prevention before release, or earlier if development hazards require it.
