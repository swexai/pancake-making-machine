# PCB Verification & Validation Report — SWEXAI-CTRL Rev 0.1
**Document:** SWEXAI-HW-VVR-001 · **Version:** 0.1 · **Date:** 2026-12-11  
**Status:** IN PROGRESS · **Release:** NOT APPROVED

## 1. Executive summary
Initial power-up tests indicate basic 24 V conduction and 5 V regulation at U21. Unloaded and 1 kΩ output: 5.06 V; 100 Ω output: 5.05 V. Basic multimeter checks found no obvious direct continuity between field and logic grounds. Fault performance of the input protection, isolation qualification, interfaces, and machine validation have **not** been tested.

## 2. Test setup and controlled configuration
| Field | Record |
|---|---|
| Device under test | SWEXAI-CTRL PCB Rev 0.1; serial unrecorded |
| Source | Korad bench power supply, nominal 24 V; current limit reported 100 mA |
| Measurement | Digital multimeter; make/model/calibration unknown |
| Converter | U21 RECOM R-78K5.0-1.0 per commissioning discussion |
| Loads | 1 kΩ and 100 Ω from U21 pin 3 to pin 2 |
| External connections | STM32 and field loads disconnected during reported rail tests |
| Evidence | Operator-reported commissioning readings; no signed lab log or photographs attached |

## 3. Measured verification results
| ID | Test | Observed | Status |
|---|---|---|---|
| PWR-001 | J2 positive → GND_FIELD | 23.9 V | PASS |
| PWR-002 | +24V_IN → GND_FIELD | 23.9 V | PASS |
| PWR-003 | +24V_PROTECTED → GND_FIELD | 23.7 V | PASS (basic conduction) |
| PWR-004 | +24V_IN → +24V_PROTECTED | +0.23 V | PASS (basic conduction) |
| PWR-005 | U21 output unloaded | 5.06 V | PASS |
| PWR-006 | U21 output, 1 kΩ | 5.06 V | PASS |
| PWR-007 | U21 output, 100 Ω | 5.05 V | PASS |
| PWR-008 | Other tested +5V_FIELD locations | 5.06 V | PASS (sampled) |
| PWR-009 | +5V_FIELD → GND_FIELD, load removed | 6.7 kΩ / OL reversed | PASS (basic short check) |
| PWR-010 | GND_FIELD → GND_LOGIC | OL | PASS (continuity only) |
| PWR-011 | +24V_PROTECTED → GND_FIELD | ~48 kΩ (200 kΩ range) | PASS (basic short check) |
| PWR-012 | Korad during 100 Ω test | 0.016 A, ~0.4 W | PARTIAL (CV not explicitly logged for this measurement) |
| PWR-013 | +5V_FIELD to logic-side 5 V rail | Not measured | PENDING |
| PWR-014 | Input fault / overcurrent protection | Not tested | PENDING |
| PWR-015 | Startup/inrush/thermal soak | Not tested | PENDING |
| IO-001 | Eight isolated inputs | Not tested | PENDING |
| IO-002 | ULN2803 outputs | Not tested | PENDING |
| MOT-001 | Theta interface | Not tested | PENDING |
| MOT-002 | Radial interface | Not tested | PENDING |
| TMP-001 | MAX31865 / PT100 | Not tested | PENDING |
| SAFE-001 | Emergency stop and interlocks | Not tested | PENDING |
| INT-001 | STM32 logic-side interface | Not tested | PENDING |

## 4. Engineering interpretation
At 100 Ω, measured 5.05 V yields ~50.5 mA output and ~0.255 W in the resistor. Korad indication 0.016 A × nominal 24 V ≈0.384 W, shown as approximately 0.4 W. Converter efficiency cannot reliably be established from these readings because of other PCB loads and limited meter resolution.

Directly measured 0.23 V drop is consistent with the separate 23.9 V / 23.7 V readings after rounding, but does **not** qualify surge or fault protection. The 6.7 kΩ / OL polarity-dependent resistance is not a dielectric withstand or insulation resistance test.

## 5. Open items and risks
| Priority | Risk / action |
|---|---|
| HIGH | Confirm exact schematic power topology, labels, fuse/diode/TVS coordination and regulator decoupling |
| HIGH | Verify logic-side supply, STM32 compatibility and intended field/logic isolation |
| HIGH | Validate E-stop, cover interlock, outputs, motion and temperature control |
| MEDIUM | Record PCB serial, pads/test points, instrument identification/calibration, and photos |
| MEDIUM | Recheck CV indicator during 100 Ω load test |
| MEDIUM | Complete defined thermal and extended-load tests |

## 6. Verification versus validation
This document records initial PCB verification evidence only. Machine-level validation—including baking/dispense timing, safe stops, temperature behavior, and operating modes—has not been performed.

## 7. Release disposition
**NOT APPROVED** for integrated machine operation. Continue controlled current-limited subsystem commissioning. These results do not authorize mains heater operation or production use.

## 8. Revision and sign-off
v0.1 — 2026-12-11 — Initial record from reported power commissioning measurements.  
Prepared from operator-reported data; independent review and sign-off pending.

> This Markdown edition preserves the contents of the v0.1 PDF report for review in GitHub.
