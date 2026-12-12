# PCB Verification Test Plan — SWEXAI-CTRL Rev 0.1
**Document:** SWEXAI-HW-VTP-001 · **Version:** 0.1 · **Date:** 2026-12-11 · **Status:** Draft

> Engineering draft. Acceptance criteria are preliminary until reconciled with the actual KiCad schematic, BOM, and component datasheets.

## 1. Objective and scope
Define reproducible pre-power, power, functional, and safety checks for the SWEXAI-CTRL PCB for the injera-making machine. Covers 24 V distribution, field 5 V, field/logic separation, STM32 interface, digital inputs/outputs, two stepper interfaces, and temperature sensing.

## 2. Conditions and safety
Use a current-limited Korad bench supply, DC multimeter, insulated probes, correctly rated load resistors and documented wiring. During initial power verification, keep STM32 NUCLEO, motor drivers and external field loads disconnected. Power OFF before changing connections. Never measure resistance on an energized PCB. Avoid probe slips across adjacent U21 pins. Mains-powered heaters are excluded until a separate reviewed electrical-safety procedure is approved.

## 3. Baseline
| Item | Record |
|---|---|
| Hardware | SWEXAI-CTRL Rev 0.1; serial number not recorded |
| Converter | U21 RECOM R-78K5.0-1.0; pin 1 +24V_PROTECTED, pin 2 GND_FIELD, pin 3 +5V_FIELD (reported mapping) |
| Supply | Korad nominal 24 V, 100 mA limit for first checks |
| References | Final KiCad sources, schematic PDF, populated BOM, PCB assembly/build IDs: attach before release |
| Instruments | Korad model/serial, DMM model/calibration: not recorded |

## 4. Test records
For every test, capture source settings, test-point IDs, probe polarity, measurements/units, tester, date/time, and useful photographs. Status: **PASS** meets specified criterion; **FAIL** out of range; **PARTIAL** incomplete evidence; **PENDING** not performed; **BLOCKED** missing prerequisite or unsafe to perform.

## 5. Power verification
### PWR-A — Pre-power
Remove temporary loads; disconnect Korad. Check for no sustained near-zero resistance between relevant rails and grounds. Reverse DMM leads if semiconductors affect the reading. Check GND_FIELD against GND_LOGIC. Document meter range. OL is not certified isolation.

### PWR-B — 24 V distribution
Set Korad to 24 V and 100 mA limit. Apply power briefly. Measure J2 positive, +24V_IN, and +24V_PROTECTED relative to GND_FIELD. Measure +24V_IN (red) to +24V_PROTECTED (black). Verify CV mode.

### PWR-C — U21 output
Measure U21 pin 3 relative to pin 2 unloaded, with 1 kΩ, and with 100 Ω (resistor rating ≥0.5 W). Log Korad input current, power, and CV/CC status at each load. Never change loads while powered.

### PWR-D — Field distribution
With external loads disconnected, measure accessible +5V_FIELD locations relative to GND_FIELD and compare with U21 output. Record actual test-point identifiers.

### PWR-E — Protection
Review fuse, diode, TVS and wiring/trace ratings against the schematic. Write a separate controlled overcurrent/surge procedure before testing any faults. The observed 0.23 V drop does **not** qualify the fault-protection path.

## 6. Planned subsystem tests
| Subsystem | Acceptance principle |
|---|---|
| Logic power / STM32 | Identify logic rails, check polarity, avoid backfeed, confirm I/O compatibility before connection |
| 8 PC817 digital inputs | Verify each channel, field thresholds, polarity, truth table, isolation arrangement |
| ULN2803 digital outputs | Verify polarity, off-state, rated dummy loads, and clamp behavior |
| Theta / radial | Check enable/direction/step pulse frequency, stop behavior, deployment modes; isolate driver initially |
| MAX31865 / PT100 | Verify reference resistor, RTD topology, SPI communication, fault codes, measured temperature/calibration |
| Safety | Confirm E-stop and cover interlock reactions, output de-energization, reset, and fault response |

## 6A. Motor-driver compatibility test gate
Actual driver: TB6600 with label DC 9–42 V; motor STEPPERONLINE 23HS32-4004S. Before any powered testing, confirm the exact module's PUL/DIR/ENA input specifications, common-anode wiring, and that NUCLEO USB +5V_CONTROL can safely source the optocoupler currents. Verify control input and return domains. With motor power disconnected, use a protected, current-limited test configuration to measure ULN2803 LOW output voltage and TB6600 PUL input current, then verify timing with a scope/logic analyzer. Do not rely on current assumptions for DRI0043 (a different driver). Motor current DIP settings must be checked against the motor 4 A/phase rating and actual TB6600 module labeling. Power OFF before changing DIP switches, wiring, or connecting/disconnecting motor windings.

## 7. Completion and release
Required tests PASS; deviations resolved or formally risk-accepted; schematic/PCB/BOM baselines attached; safety evidence appropriate for deployment; authorized sign-off. Initial power checks do not authorize mains heater use or integrated machine operation.

## 8. Sign-off
Tester: pending · Hardware reviewer: pending · Release approver: pending.

> This Markdown edition preserves the contents of the v0.1 PDF test plan for review in GitHub.
