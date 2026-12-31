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
| PWR-013 | +5V_FIELD to +5V_CONTROL | OL | PASS (basic continuity only) |
| PWR-014 | Input fault / overcurrent protection | Not tested | PENDING |
| PWR-015 | Startup/inrush/thermal soak | Not tested | PENDING |
| IO-001 | Eight isolated inputs | Not tested | PENDING |
| IO-002 | ULN2803 outputs | Not tested | PENDING |
| MOT-001 | Theta interface | Not tested | PENDING |
| MOT-002 | Radial interface | Not tested | PENDING |
| TMP-001 | MAX31865 / PT100 | Not tested | PENDING |
| SAFE-001 | Emergency stop and interlocks | Not tested | PENDING |
| INT-001 | STM32 logic-side interface | Not tested | PENDING |

## 3A. Follow-up commissioning — 2026-12-12

### Field / logic continuity and standalone NUCLEO

| Test family | Results | Assessment |
|---|---|---|
| ISO-001..003 | +5V_FIELD/+5V_CONTROL OL; +24V_PROTECTED/GND_LOGIC OL; GND_FIELD/GND_LOGIC OL | Basic unpowered checks PASS; **not** dielectric isolation qualification |
| LOG-001..003 | +5V_CONTROL/GND_LOGIC OL; +3V/GND_LOGIC OL; +5V_CONTROL/+3V OL | No direct low-resistance path detected |
| LOG-004..006 | Continuity detected from the three logic rails to their designated NUCLEO connector pads | Continuity PASS; voltage source direction and power budget unverified |
| LOG-007..010 | NUCLEO alone on USB: 3.30 V and 5.09 V, power LED ON, no unusual heating | Standalone checks PASS |
| LOG-011..012 | JP5 = U5V; JP1 jumper removed | Configuration recorded |

**NUCLEO was not yet connected to the SWEXAI carrier PCB during powered testing.** The 5 V and 3.3 V external logic load budgets and backfeeding hazards remain under review.

### Schematic-based preliminary current budgets (not measured)

- Eight PC817 logic pull-ups: eight 10 kΩ at 3.3 V -> ~2.64 mA with all inputs pulled low.
- MAX31865/PT100: ~8 mA working estimate only; must be checked against complete datasheet and excitation topology (avoid double-counting currents).
- ULN2803: six driven GPIO inputs, <~7.33 mA rough resistor-only upper bound at 3.3 V; actual input currents require characterization.
- TB6600 control optocouplers fed by +5V_CONTROL: **unknown**. A prior estimate based on a different driver (DRI0043) must not be used as TB6600 acceptance evidence.

### Stepper interface and motor

| Verification | Recorded evidence | Assessment |
|---|---|---|
| MOT-003..005 | J12_1 pins 1/3/5 connected to +5V_CONTROL; U10 O1/O2/O3 to pins 2/4/6; no direct short across PUL, DIR, EN input pairs | Unpowered wiring checks PASS, reported by operator |
| MOT-006 | TB6600 label DC 9–42 V; intended 24 V supply | Supply **voltage** compatible; load-current capability not yet proved |
| MOT-007 | DIP OFF/ON/OFF/OFF/ON/OFF (SW1..SW6); user-supplied driver table interpreted as 1/8 microstepping, 3.0 A current setting | Settings recorded; verify driver's exact current convention before sustained operation |
| MOT-008 | STEPPERONLINE NEMA 23 23HS32-4004S; nominal 4 A/phase per earlier identification | Model documented |
| MOT-009..012 | Black/green 1.1 Ω; red/blue 1.1 Ω; probes shorted 0.4 Ω; black/red OL | Approx. 0.7 Ω winding each after subtracting lead resistance; basic winding checks PASS |
| MOT-013..014 | No energized ULN2803→TB6600 input-current test or motor-rotation test | **PENDING/BLOCKED** |

Two-wire DMM values are approximate, not precision four-wire resistance measurements. The ULN2803/TB6600 combination has **not** yet passed a powered compatibility test.

## 4. Engineering interpretation
At 100 Ω, measured 5.05 V yields ~50.5 mA output and ~0.255 W in the resistor. Korad indication 0.016 A × nominal 24 V ≈0.384 W, shown as approximately 0.4 W. Converter efficiency cannot reliably be established from these readings because of other PCB loads and limited meter resolution.

Directly measured 0.23 V drop is consistent with the separate 23.9 V / 23.7 V readings after rounding, but does **not** qualify surge or fault protection. The 6.7 kΩ / OL polarity-dependent resistance is not a dielectric withstand or insulation resistance test.

## 5. Open items and risks
| Priority | Risk / action |
|---|---|
| HIGH | Confirm exact schematic power topology, labels, fuse/diode/TVS coordination and regulator decoupling |
| HIGH | Verify logic-side supply, STM32 compatibility and intended field/logic isolation |
| HIGH | Validate E-stop, cover interlock, outputs, motion and temperature control |
| HIGH | Measure TB6600 control input current and low-level voltage with ULN2803 drive before approving motor operation |
| MEDIUM | Confirm NUCLEO USB and 3.3 V regulator budgets and check for rail backfeed before integrated power-up |
| MEDIUM | Record PCB serial, pads/test points, instrument identification/calibration, and photos |
| MEDIUM | Recheck CV indicator during 100 Ω load test |
| MEDIUM | Complete defined thermal and extended-load tests |

## 6. Verification versus validation
This document records initial PCB verification evidence only. Machine-level validation—including baking/dispense timing, safe stops, temperature behavior, and operating modes—has not been performed.

## 7. Release disposition
**NOT APPROVED** for integrated machine operation. Continue controlled current-limited subsystem commissioning. These results do not authorize mains heater operation or production use.

## 8. Revision and sign-off
v0.1 — 2026-12-11 — Initial record from reported power commissioning measurements.\
2026-12-12 addendum — logic/continuity, NUCLEO standalone, stepper wiring, TB6600 settings, NEMA 23 winding measurements.  
Prepared from operator-reported data; independent review and sign-off pending.

> This Markdown edition preserves the contents of the v0.1 PDF report for review in GitHub.

## 3B. Follow-up commissioning — 2026-12-19 to 2026-12-20 (SPI, controller, safety readiness)

**Test context.** NUCLEO-F446RE powered from USB, supplying the MAX31865 logic rail; Korad 5 V and Mean Well 24 V kept OFF for temperature/SPI diagnostics. No PT100 probe or heater was connected. Firmware remained in `SIMULATION_MODE = 1`. All results below are operator-reported; screenshots were shared in the commissioning conversation but are not attached to this repository.

| Test ID(s) | Test / evidence | Result | Interpretation |
|---|---|---|---|
| TMP-002 | U11 MAX31865 VDD-to-GND_LOGIC = **3.29 V** | PASS | Correct local logic voltage at measurement time |
| TMP-003 | PA4 / U11 CS idle = **3.29 V** after clean rebuild and reconnection | PASS | Active-low chip select deselected when idle. Earlier 0.06 V observation resolved; exact reason not proven |
| TMP-004..007 | Continuity: PA4→CS pin 16; PA5→SCLK pin 15; PA6→SDO/MISO pin 17; PA7→SDI/MOSI pin 14 | PASS (operator continuity reports) | Validated point-to-point DC connections only; does not by itself prove signal integrity |
| TMP-009 | Earlier register reads intermittent `0xFF`/`0x80`; write/read test returned `0x08` instead of `0x10` | Historical FAIL | During diagnosis, an incorrect header connection (J15) was corrected; configuration, build, and SPI clock were changed. Root cause not conclusively isolated |
| TMP-008 | **RTDTEST: initial=0x00, test=0x10, restored=0x00; PASS** | **PASS** | Correct bidirectional MAX31865 configuration-register transaction, reversible write, and restoration at the tested clock/configuration |
| TMP-010 | Actual PT100 readout, resistance conversion, sensor wiring/fault handling | PENDING | Serial output `SIM: Temp=...` is simulated, not measured plate temperature |
| MOT-015 | Bench STEP PWM and ULN2803 ENABLE level/timeout diagnostics | PARTIAL | Electrical-level exercises completed; no qualification of powered motor stopping, thermal behavior, or driver control-current envelope |
| SAFE-002 | 2NC emergency-stop button reportedly received | PENDING | Contacts, switch ratings, wiring, power isolation, and fail-safe behavior not yet tested |
| PWM-001 | TIM4 CH1 / PB6 pump output | PENDING | Operator reports a local configuration fix; latest reviewed GitHub code still used output compare (not PWM). No live waveform measurement |

**Confirmed MAX31865 assembly/package:** DigiKey order identified `MAX31865AAP+` (20-SSOP), U11. SDO is pin 17, SDI pin 14, SCLK pin 15, and CS pin 16. The above continuity tests were checked against this package.

**Working SPI setup at PASS:** SPI1 CPOL LOW, CPHA second edge (**Mode 1**), baud-rate prescaler **256**, software CS on PA4 held HIGH at idle. The earlier prescaler 4 setup produced unreliable register values. This successful bench transaction is not yet a full temperature-sensing qualification or sustained communication stress test.

**Evidence and safety gates:** Retain power and measurement screenshots in the controlled record before final sign-off. The emergency-stop is **not installed or validated**; do not approve powered motor motion based on firmware timeouts or the pushbutton merely arriving. The external 24 V motor and mains heater power must remain isolated during the described SPI bench work.

**Change of status from initial v0.1:** The original `TMP-001`, `MOT-001`, `INT-001` umbrella rows in section 3 reflected the *2026-12-11 baseline*. They are not updated in place; later **partial subsystem progress** is captured by the numbered follow-up tests above. The full RTD/temperature, motor, and integration requirements remain open.

### Current disposition (2026-12-20)

- **PASS:** Basic distribution tests previously recorded, STM32 USB supply basics, four SPI wire continuity checks, MAX31865 supply/CS idle and reversible SPI register transaction.
- **PARTIAL / not qualified:** Theta STEP/ENABLE electrical diagnostics, complete STM32 integration and motor-driver interface, TIM4 PWM configuration, isolation assurance.
- **PENDING / BLOCKED:** 3-wire PT100 measurement and fault simulation, rated E-stop system/cover interlock, powered motor functional and safe-stop validation, all input/output channel verification, overcurrent/surge/fault coordination, heater safety and machine-level validation.

**Release disposition remains: NOT APPROVED.** This addendum is a record of bench commissioning, not a machine safety certification.

## 8A. Change log addendum
2026-12-20 — Recorded MAX31865 U11 3.29 V supply, corrected CS idle state, four SPI continuity PASS results, successful Mode 1 / prescaler-256 RTDTEST read/write/restore, unresolved PT100 and safety work, and TIM4 GitHub-versus-local discrepancy. Prior report sections retained as historical baseline.


## 3C. Bench motor-control and E-stop monitoring preparation — recorded 2026-12-25

**Scope and evidence.** Consolidated from operator-reported commissioning checkpoints completed after the 2026-12-20 addendum, through step 8.17D-365. Individual measurement timestamps, meter calibration, photographs, and independent sign-off are not available in the repository. This section documents *bench electrical checks*, not energized driver or motor acceptance. Except for STM32 USB-only firmware/logic diagnostics, Mean Well motor supply remained unpowered. The PCB 24 V field E-stop supply was **not energized** in this sequence.

### Controller-to-ULN2803-to-TB6600 electrical diagnostics

| ID | Checkpoint / observation | Status and limits |
|---|---|---|
| MOT-016 | STM32 PB3 / TIM2_CH2 100 Hz, 50% PWM measured **1.64 V DMM average**, GPIO HIGH **3.29 V** | PASS for reported signal-level bench diagnostic only; not oscilloscope timing verification |
| MOT-017 | PCB U10 ULN2803 STEP sink: PUL− idle **4.77 V**, asserted **0.60 V**, dynamic **2.69 V average** at 100 Hz/50%; +5 V via 4.7 kΩ pull-up | PASS for logic-only bench conditions; TB6600 physically disconnected during dynamic diagnostic |
| MOT-018 | PCB DIR sink: idle **4.77 V**, asserted **0.63 V**, following rework of an identified open/poor PCB solder joint | PASS after repair for bench levels/continuity; repair rework and lot traceability to document |
| MOT-019 | PCB ENA ULN2803 output previously switched to approximately **0.6–0.74 V** asserted and approximately **4.77 V** released | PASS for electrical output switching only; actual TB6600 enable polarity/behavior **NOT VERIFIED** |
| MOT-020 | J12_1 ↔ TB6600 control: PUL+/- (pins 1/2), DIR+/- (pins 3/4), ENA+/- (pins 5/6); operator reported continuity PASS for all six; PUL−↔DIR− = **OL** | PASS for wiring continuity and preliminary no-direct-short checks |
| MOT-021 | With all power disconnected: PUL−↔DC− = **OL**; DIR−↔DC− = **OL**; ENA−↔DC− = **OL** | PASS only as basic DMM no-low-resistance checks; **not** dielectric/galvanic isolation certification |
| MOT-022 | Motor phase wiring A+ black/A− green, B+ red/B− blue; STEPPERONLINE 23HS32-4004S label **4.0 A/phase**, **2.4 N·m**; TB6600 switch SW2/SW5 ON and others OFF recorded as **1/8 (1600 pulses/rev), 3.0 A (3.2 A peak on displayed table)** | Configuration/identification recorded; full-current torque and thermal qualification unperformed |
| MOT-023 | Mean Well HDR-150-24 → 10 A / 32 VDC Littelfuse ATO fuse / holder → Würth 471006268142 manual switch → TB6600 DC+; DC− return; switch OFF **OL**, ON **0.03 Ω**; TB6600 DC+↔DC− **OL**; polarity/branch continuity PASS | PASS for unpowered wiring checks only. Fuse/source fault coordination and switch capacitive-inrush suitability **not qualified**; switch **not** a safety E-stop |
| MOT-024 | STM32 reported boot banner **“Welcome to YASMIN – Injera Machine Control v1.0”**; diagnostic compile settings confirmed by operator: `SWEXAI_STEP_COMMISSIONING=1`, `SWEXAI_MOTOR_TEST_ENABLED=0`, `SWEXAI_PCB_LOGIC_PWM_DIAGNOSTIC=0`, `SWEXAI_ISOLATED_PB3_PWM_DIAGNOSTIC=0`, `SIMULATION_MODE=1` | PASS for observed serial startup; firmware build/version hash and production configuration qualification outstanding |
| MOT-025 | TB6600 driver power **OFF** at latest checkpoint; **no energized motor rotation performed** | **BLOCKED** pending appropriate hardware stopping, E-stop input commissioning, loaded TB6600 optocoupler/current/timing test and release approval |

### E-stop monitoring wiring (not safety-system validation)

| ID | Checkpoint / observation | Status and limits |
|---|---|---|
| SAFE-003 | E-stop monitoring NC contact: released **continuity**, pressed **OL** | PASS for contact mechanical/electrical continuity response only; contact block part/rating not documented |
| SAFE-004 | NC output → J2 pin 1 **continuity**; J2 pin 2 ↔ J_24V_INPUT1 pin 2 `GND_FIELD` **continuity** | PASS for operator-reported wiring continuity |
| SAFE-005 | Unpowered J2 pin 1 ↔ J2 pin 2 **6.2 kΩ** with NC contact released | PASS as preliminary no-direct-short check only; not PC817 input functional proof |
| SAFE-006 | Mean Well −V ↔ J_24V_INPUT1 pin 2 **continuity**; Mean Well +V ↔ J_24V_INPUT1 pin 1 **continuity** | PASS for unpowered conductor continuity; no assertion of powered input or complete branch protection qualification |
| SAFE-007 | STM32 debugger `g_fault_status.fault_flags = 1`; reported `FAULT_ESTOP` remains latched while 24 V E-stop field supply is unpowered | PASS for observed firmware blocking response; actual switch press/release-to-PA0 electrical function **PENDING** |
| SAFE-008 | Independent hardware emergency motor-power stopping arrangement, safe reset/restart and contactor/safety controller review | **NOT INSTALLED / NOT VALIDATED**. Firmware monitoring and Würth manual switch do not substitute for validated hardware stopping |

**Power-domain clarification:** `J_24V_INPUT1` pin 1 = `+24V_IN`, pin 2 = `GND_FIELD` for the PCB field circuits; it is not the TB6600 DC+ supply connector. `J2` receives the switched E-stop field signal for PC817/PA0 monitoring. Neither path was powered in the final checks. The external TB6600 24 V circuit was wired but was **OFF** throughout this checkpoint sequence.

**Unresolved power-protection record:** Onboard F1 was earlier identified as a 500 mA fuse without documented DC interruption qualification. An external 10 A / 32 VDC ATO fuse and holder were assembled for the **TB6600 branch**, but their coordination with the Mean Well current limit is not established. Separate protection/rating and present wiring state for the **PCB field 24 V branch** remain to be documented; earlier tests of +24V_PROTECTED conduction are not proof of fault protection.

**Mandatory hold points before powered motor commissioning:** independent and suitable hardware stopping/isolation design validated for the bench hazard; verified input/motor-power protection; secure mechanical mounting and wiring; E-stop field circuit powered and checked for expected PA0 behavior under a controlled procedure; existing `FAULT_ESTOP` resolved by the intended safety circuit rather than a firmware bypass; controlled TB6600 enable polarity, input currents/pulse timing and motor current/thermal tests. No TB6600 energization, motor movement, or safety sign-off is claimed by this addendum.

**Disposition remains: NOT APPROVED.** Detailed E-stop/safety commissioning is deferred to the next session at the operator's request.

## 3D. Acquired K1 — de-energized contact verification (2026-12-28)

Operator reported the following measurements in response to the unpowered LC1D12BL contact test procedure. Instrument ID, numerical closed-contact resistance and photographs not supplied. Review pending.

| ID | Contact pair | Expected | Reported | Status |
|---|---|---|---|---|
| BC-P02.1 | 1L1–2T1 | OL / no continuity | OL | PASS (static continuity only) |
| BC-P02.2 | 3L2–4T2 | OL / no continuity | OL | PASS (static continuity only) |
| BC-P02.3 | 5L3–6T3 | OL / no continuity | OL | PASS (static continuity only) |
| BC-P03.1 | 13–14 (NO auxiliary) | OL / no continuity | OL | PASS (static continuity only) |
| BC-P03.2 | 21–22 (NC auxiliary) | Continuity | Continuity | PASS (static continuity only) |

All five reported states match the expected de-energized state. No coil energization, loaded contact operation, DC breaking/inrush, mirror-contact failure detection, safe stopping or restart performance is demonstrated. Next: unpowered S3 and both S2 contacts, then reviewed coil-only test with driver disconnected. Overall release remains NOT APPROVED; motor power remains OFF.

## 3E. S3 reset button — unpowered precheck (2026-12-29)

BC-P04: Schneider ZB5AA3 + ZB5AZ101, NO contact 13–14. Expected sequence: released OL, pressed continuity, released again OL. Operator reports **PASS** for the sequence; individual readings were not separately supplied. Review pending. This is an unpowered contact-function check, not DC switching or safe restart verification. Next: BC-P05, independently check both S2 NC contacts. Overall release remains NOT APPROVED; motor power remains OFF.

## 3F. S2 emergency stop — unpowered precheck (2026-12-29)

BC-P05: LA38, two NC contact blocks. Requested sequence for each isolated contact: released continuity, latched pressed OL, twist release continuity; confirm mechanical latching. Operator reports **PASS** for the requested sequence; individual readings, terminal labels and latch observations were not separately supplied. Review pending. This does not establish positive-opening certification, DC load suitability, channel isolation or independent stopping. Next: BC-P06 standalone K1 coil test using isolated current-limited laboratory supply, all other equipment disconnected. Overall release remains NOT APPROVED; motor power remains OFF.

## 3G. K1 standalone coil activation — basic functional PASS (2026-12-29)

| Reading | Current | Displayed power |
|---|---:|---:|
| 1 | 0.111 A | 2.6 W |
| 2 | 0.110 A | 2.6 W |
| 3 | 0.109 A | 2.6 W |

Mean current 0.110 A; spread 0.002 A. [Schneider nominal coil consumption](https://shop.se.com/pro/ae/en/product/lc1d12bl-contactor-tesys-deca-3p-3no-ac-3-3e-440v-12a-24v-dc-low-consumption-coil-screw-clamp-terminals/) is 2.4 W at 20 °C (0.100 A at 24 V). Observations are consistent with approximate expected consumption; no manufacturer tolerance band asserted. Operator subsequently confirmed 24 V, CV ON, CC OFF, one activation click and one release click, with the same behavior in all three repetitions. BC-P06 PASS for basic coil activation/release; review pending. Physical coil label and instrument identification are not separately confirmed; BC-P01 remains open. Audible actuation does not establish electrical transfer of every contact; next perform BC-P06B isolated dry-contact transfer precheck. No loaded switching or safety qualification; motor power remains OFF.

## 3H. K1 isolated contact transfer — anomaly (2026-12-29)

BC-P06B: operator reports all requested states PASS except main pole 3L2–4T2 with coil energized: displayed **256**, no continuity beep. Display units and meter mode not confirmed. Preliminary test criterion **FAIL**, root cause unresolved. Other states are operator-reported passes without individual numeric readings. BC-P06 coil activation result remains PASS. Possible explanations include probe/terminal contact, meter mode, low-current behavior of power contacts or a device fault. Schneider [FAQ FA344240](https://www.se.com/us/en/faqs/FA344240/) advises testing contactors under load rather than relying on a digital meter. Thus this result alone neither proves a defective contactor nor qualifies it. Hold K1 integration; investigate with safe isolated comparison and obtain appropriate manufacturer/supplier-approved load verification before accepting the component. Do not bypass the suspect pole or connect the motor driver. Overall release NOT APPROVED.

### 3H.1. Operator correction — BC-P06B-R1 (2026-12-29)

Operator subsequently reports 3L2–4T2 PASS and attributes the initial 256/no-beep observation to loose probing. With the earlier reported passes for the remaining pairs, BC-P06B is now **PASS for preliminary dry-contact state transfer**. Initial failed observation retained for traceability; no numerical closed-contact resistance, independent root-cause confirmation or loaded verification supplied. The specific diagnostic hold arising from the loose-probe observation is lifted for unpowered Circuit B preparation only. K1 remains unqualified for switching TB6600 DC power. BC-P01 identification, branch protection, loaded switching, safe stop/restart and review remain open. Next: BC-P07 unpowered control wiring/inspection; no power until applicable prerequisites are met. Release NOT APPROVED.

## 3I. S2 terminal identification discrepancy (2026-12-29)

Operator reports S2 terminals 11/12 and 23/24. Conventional IEC markings indicate 11–12 NC and 23–24 NO, not two NC contacts. Exact device contact behavior requires retest. BC-P05-R1 PENDING; prior BC-P05 historical PASS does not establish a two-NC configuration. Reserve 11–12 for Circuit B only if verified, leave 23–24 unwired and do not implement it as a second NC J2 channel. Circuit C allocation must be reviewed; a compatible additional NC block or replacement two-NC device may be required. Positive-opening, rating and protection verification remain open. No powered assembly authorization.

## 3J. S3 physical terminal marking clarification (2026-12-29)

Operator reports S3 markings 3 NO and 4. Schneider confirms [ZB5AZ101 includes ZBE101 NO contact](https://www.se.com/us/en/faqs/FA114806/). Use S3:3 and S3:4 in wiring documents rather than earlier 13/14 nomenclature; K1 auxiliary 13/14 unchanged. BC-P04 prior operator-reported PASS retained; no new electrical test results claimed. Confirm actual connection pair before assembly. S2 contact-type retest BC-P05-R1 remains pending. No power authorization.

## 3K. Circuit B assembly status (2026-12-29)

Operator reports wiring completed. BC-P07 PARTIAL; actual connection inspection, mounting, fuse/holder status, S2 contact retest and continuity measurements remain unconfirmed. No claim of correct assembly or powered operation. Follow unpowered inspection and path checks below in VTP. No energization until prerequisites are resolved; TB6600 disconnected, release NOT APPROVED.

## 3L. S2 retest and Circuit B unpowered path checks — reported PASS (2026-12-29)

In response to a request confirming S2 retest, all four BC-P07A path checks, A2-to-return continuity and mounting, operator reports “all pass, F2 is 5 A”. Interpreted as aggregate PASS for requested electrical prechecks; no individual numerical readings or mounting details supplied. S2:11–12 NC and 23–24 NO confirmed by reported retest; 23–24 remains unused. BC-P05-R1 and BC-P07A PASS for preliminary unpowered checks only. BC-P07 remains PARTIAL pending protection/configuration review. F2 actual reported rating 5 A (prior candidate 1 A); exact fuse type, DC voltage/breaking rating and holder not confirmed. Mean coil current 0.110 A; 5 A is approximately 45 times that current, and will not be relied on as protection with a 0.200 A current-limited laboratory supply. No fuse coordination or component DC rating approval implied. Before powered control-only tests, verify wiring/mounting, actual fuse/holder and contact DC ratings and approve isolated Korad test protection; never connect the Mean Well, PCB or TB6600 for this first test. Circuit C second NC remains unresolved. Release NOT APPROVED.

### 3L.1. Control conductor clarification (2026-12-29)

Operator reports control wire “1mm”, provisionally interpreted as nominal 1.0 mm² conductor cross-section (not diameter). This is ample in terms of normal measured coil current and proposed 0.200 A lab current limit, subject to confirmation of actual cross-section, conductor/insulation type, terminal compatibility, termination and mounting. No fault protection or powered-test approval follows. F2 DC rating/holder and control-contact DC ratings remain open.

### 3L.2. F2 voltage and S2 marking evidence (2026-12-29)

Operator confirms F2 32 V DC, previously reported 5 A. Voltage rating exceeds nominal 24 V; fuse breaking capacity, exact part, holder and coordination remain unverified. Operator photograph (image(20261229-013618).webp, supplied in chat, not stored in repository) shows CNAOM LA38, Ui 440 V, Ith 10 A, AC-15, DC-13, GB/T 14048.5, CE and CCC marks. Ui is insulation voltage and Ith thermal current, not rated DC-13 operational current (Ie). DC-13 is appropriate in principle for electromagnetic DC loads, but the photo does not specify Ie at 24 V DC or establish direct opening/safety certification. Manufacturer [push-button catalogue](https://www.cnaomele.com/product-category/switch-control/push-button/) lists LA38-11ZS at 5 A without voltage/category-specific operational rating; exact subtype and suitability not established. Obtain supplier/manufacturer 24 V DC-13 rating for actual NC block (or substitute documented suitable component), confirm holder/termination/mounting and review control-only protection before powered Circuit B tests. The 5 A fuse cannot be relied on to clear faults at 0.2 A current limit. BC-P07 remains PARTIAL. No motor or powered control test authorization.

### 3L.3. S2 operational current report (2026-12-29)

Operator reports specific DC-13 operational current 5 A in response to request for the 24 V DC rating. Record as operator-reported, provisionally interpreted at 24 V; manufacturer voltage/category-specific evidence for the actual CNAOM contact block not obtained. CNAOM [catalogue](https://www.cnaomele.com/product-category/switch-control/push-button/) lists 5 A rated current but does not establish that voltage/category combination. If applicable at 24 V, 5 A / 0.110 A = about 45.5 times measured steady coil current, not a safety factor or fuse selection. BC-P07 remains PARTIAL. Conditional next step: coil-only functional testing after confirming that the rating applies at 24 V, secure insulated mounting/terminations, suitable fuse/holder and reviewed isolated 24 V / 0.200 A Korad protection arrangement and control-contact suitability. No motor supply or safety approval; no permanent protection approval. Retain supplier source when available.

## 3M. Circuit B normal functional sequence — reported PASS (2026-12-29)

Operator reports “pass, exactly as expected” in response to BC-B01…B05. Requested setup: isolated Korad 24 V / 0.200 A, coil-only, Mean Well, PCB, USB and TB6600 disconnected. Actual settings, isolation and pre-test protection review not separately reconfirmed; no individual current/voltage readings supplied. Aggregate operator report supports the following preliminary functional results:

| Test ID | Action | Expected behavior, reported matched | Status |
|---|---|---|---|
| BC-B01 | Initial control supply ON | K1 remains OFF | PASS |
| BC-B02 | Press S3 RESET | K1 activates | PASS |
| BC-B03 | Release S3 RESET | K1 remains activated | PASS |
| BC-B04 | Press S2 E-STOP | K1 deactivates | PASS |
| BC-B05 | Release S2 with S3 released | K1 remains OFF | PASS |

Normal reset, self-holding, stop command and release with reset released work as reported. No confirmation of main-pole power interruption under load, stopping time, monitored reset or fault tolerance. BC-P07 protection/configuration review remains PARTIAL. Next: BC-B06 (reset inhibited while E-stop latched) and BC-B07 (power loss/restoration while reset released), same isolated coil-only configuration and prerequisites; no rewiring during power-on. BC-B08…B11 remain pending, with known limitations BC-B10/B11 not to be classified as safety passes. Turn off and disconnect Korad after testing. Overall release NOT APPROVED; motor power remains OFF.

## 3N. Circuit B reset inhibition and normal power restoration — reported PASS (2026-12-29)

Operator reports “pass, exactly as expected” for BC-B06 and BC-B07. Requested setup remains isolated Korad 24 V / 0.200 A, coil-only, with all main poles, Mean Well, PCB, USB and TB6600 disconnected. Actual configuration not separately reconfirmed; individual observations, current and timing not supplied.

| Test ID | Expected behavior, reported matched | Status |
|---|---|---|
| BC-B06 | K1 remains OFF throughout | PASS |
| BC-B07 | K1 drops on power loss, stays OFF on restoration, energizes on fresh RESET | PASS |

BC-B01…B07 reported PASS for preliminary coil-only functional tests. Reset inhibition and power restoration with RESET released are demonstrated as reported; this does not establish monitored reset, safety performance or motor stopping. BC-P07 protection/configuration remains PARTIAL. Next: BC-B08 open-wire fault and BC-B09 fuse removal using safely isolated setup for wiring changes. BC-B10 held RESET and BC-B11 S1 cycling remain pending known design limitations. Overall release NOT APPROVED; motor power remains OFF.

## 3O. Circuit B pre-existing open-circuit checks — reported PASS (2026-12-29)

Operator reports “all pass” in response to BC-B08 and BC-B09, including restoration of normal operation after reconnecting W11 and reinstalling F2. Requested setup remains isolated Korad 24 V / 0.200 A, coil-only, with all main poles, Mean Well, PCB, USB and TB6600 disconnected. Actual configuration and individual observations not separately supplied.

| Test ID | Expected behavior, reported matched | Status |
|---|---|---|
| BC-B08 | K1 remains OFF with open wire and RESET pressed; normal operation after reconnection | PASS |
| BC-B09 | K1 remains OFF with fuse absent and RESET pressed; normal operation after reinstallation | PASS |

BC-B01…B09 now operator-reported PASS for preliminary functional checks only. BC-B08/B09 demonstrate inability to energize with pre-existing open paths, not dynamic fault reaction or fuse fault-current clearing. BC-P07 protection/configuration remains PARTIAL. Next: BC-B10 held RESET diagnostic, strictly isolated coil-only with no motor/driver or main-pole power. Expected design limitation is re-energization on E-stop release while RESET remains held; this is a failure of monitored reset, not a safety pass. BC-B11 deferred until a separate reviewed Circuit A test with a harmless test load or suitable design analysis; no motor energization. Overall release NOT APPROVED.

## 3P. Circuit B held RESET diagnostic — reported outcome (2026-12-29)

Operator responds “pass” to BC-B10, whose predicted sequence explicitly includes K1 energizing when S2 is released while S3 remains held. Provisionally interpret this as matching that sequence; explicit K1 state at release is still requested. The diagnostic therefore matches the known topology limitation, and the monitored-reset safety objective is **FAIL**, not PASS. If the reported meaning differs, retain the original record and append a correction after investigation. No individual states, timing or separately reconfirmed setup supplied.

**Current disposition:** BC-B01…B09 reported PASS for preliminary isolated control checks; BC-B10 diagnostic reported as matching prediction, safety objective FAIL (operator confirmation pending); BC-B11 deferred to separate reviewed harmless-load Circuit A evaluation or analysis. Open design issue: require a fresh deliberate reset after emergency-stop release and power restoration even with RESET held/stuck; assess contactor failure detection and S1 cycling. Do not solve solely by assuming normal button operation or relying on STM32 application logic. Select risk-appropriate hardware architecture with verified monitored restart behavior, qualify protection and stopping, and rerun affected tests before powered motion. BC-P07 remains PARTIAL. No additional energized testing required now; switch off/disconnect Korad. TB6600 remains disconnected. Release NOT APPROVED.

### 3P.1. Explicit BC-B10 confirmation (2026-12-29)

Operator explicitly confirms K1 turns ON when E-stop is released while RESET is held. This resolves the earlier ambiguity. BC-B10 is confirmed **FAIL against the monitored-reset objective**, even though the circuit behaves as predicted. A held reset can re-enable the power contactor without a fresh reset action. No motor motion or loaded switching was tested. Power restoration with RESET held remains an untested related case.

Design issue RST-01 OPEN: retain existing A/B topology as the historical development baseline only. Before powered motion, review a risk-appropriate independent hardware solution with monitored manual reset (reject held/stuck reset across E-stop release and supply restoration), appropriate stop inputs and external device monitoring where required. Consider reusing LC1D12BL if actual DC switching/inrush and feedback suitability are demonstrated; 21–22 is a candidate feedback contact, not a proven feedback channel. S2 contact configuration, protection coordination, S1 cycling, stopping and restart risks must be resolved. Do not equate reset with application START. No component selection, new wiring design or procurement authorization is implied. BC-B11 remains deferred; motor power remains blocked. No more energized testing required for this finding.

### 3P.2. Development scope decision — DEV-001 (2026-12-29)

Owner requests deferral of the production monitored-reset requirement implementation because E-stop release is manual and development exposure is considered low. Record as stage-limited planning decision in [ADR-007](../../development/adr/ADR-007.md), not a validated risk rating. BC-B10 remains FAIL; RST-01 remains OPEN. No retest or safety approval. Next: unpowered Circuit A inspection, followed by separately reviewed isolated harmless-load evaluation without driver/motor. Bare-motor operation remains blocked pending competent bench risk review and existing pre-power gates. P1 criteria unchanged.

## 3Q. Circuit A unpowered continuity — reported PASS (2026-12-29)

Operator reports “Circuit A tests pass” following the BC-A01 procedure. Interpreted as aggregate PASS for the seven requested unpowered checks. Individual readings and current physical configuration not separately supplied; no claim that powered tests have occurred.

| Test ID | Expected criterion, reported matched | Status |
|---|---|---|
| BC-A01.1 | F1 continuity: Continuity | PASS |
| BC-A01.2 | F1 input to K1:1L1, S1 OFF: OL | PASS |
| BC-A01.3 | F1 input to K1:1L1, S1 ON: Continuity | PASS |
| BC-A01.4 | K1:1L1–2T1 de-energized: OL | PASS |
| BC-A01.5 | K1:2T1 to W04 disconnected end: Continuity | PASS |
| BC-A01.6 | W05 return end-to-end: Continuity | PASS |
| BC-A01.7 | Isolated Circuit A positive leads to return: OL | PASS |

BC-A01 electrical prechecks PASS (operator-reported); visual/configuration review pending. Actual installed F1 rating and holder and power conductor cross-section were requested but not reconfirmed in this response; prior baseline was 10 A / 32 V DC and 1.5 mm². K1 candidate 1L1–2T1 remains unqualified for the driver DC capacitive load. No evidence of fault clearing, powered contact switching, BC-B11 or safety approval. Next: prepare BC-A02 isolated harmless-load check after identifying the available rated load and verifying the actual test arrangement and protection. DEV-001 applies; no motor/driver connection or powered motion authorization. Circuit C full wiring reference remains pending.

### 3Q.1. Circuit B drawing label reconciliation (2026-12-29)

Operator flags missing labels and reports “s3 11-12, 23-24”. Reference schematic B and combined A+B now explicitly show the last verified S2 11–12 NC, S3 3–4 NO and K1 13–14 NO/A1/A2. S2 23–24 NO remains disconnected. Latest S3 identification conflicts with BC-P04-ID and BC-P05-R1; clarification pending, no terminal reassignment or retroactive change to test results. Resolve before BC-A02 powered work.

### 3Q.2. Combined test supply configuration (2026-12-30)

Operator reports sharing the 24 V Korad output between both circuits. Record as configuration information only; shared supply matches BC-A02 concept. Actual isolation, current limit, load and terminal identity remain to be confirmed. No powered-test result claimed. Mean Well and other sources must remain physically disconnected for the proposed test; no TB6600 or motor connection.

## 3R. Combined A+B voltage-state verification — reported PASS (2026-12-30)

Operator reports “F1 3A, F2 10A 32 V DC. Test passed”. Interpret as aggregate PASS for BC-A02.1…A02.8; BC-B11 diagnostic included in prior procedure but exact result not separately stated. Shared Korad 24 V reported earlier; requested 0.200 A limit and 47 kΩ dummy load. No actual current/mode or individual voltage readings, resistor rating or reconfirmation of isolation, terminal identity and pre-power review supplied. Actual F1 3 A (DC rating not separately confirmed) and F2 10 A / 32 V DC supersede earlier reported values, not qualified. Record evidence without asserting all prerequisites were met.

| Test | Expected state, aggregate reported matched | Status |
|---|---|---|
| BC-A02.1 | K1 OFF; load near 0 V | PASS |
| BC-A02.2 | K1 OFF; load near 0 V | PASS |
| BC-A02.3 | K1 ON; load near supply voltage | PASS |
| BC-A02.4 | K1 held ON; load near supply voltage | PASS |
| BC-A02.5 | K1 OFF; load near 0 V | PASS |
| BC-A02.6 | K1 OFF; load near 0 V | PASS |
| BC-A02.7 | K1 ON; load near supply voltage | PASS |
| BC-A02.8 | K1 remains ON; load near 0 V | PASS |
| BC-B11 | K1 held, load voltage returns on S1 ON as predicted; individual result unconfirmed | DIAGNOSTIC RECORDED |

Preliminary A+B switching voltage-state sequence reported PASS only. 47 kΩ at 24 V represents about 0.511 mA, not a driver-load qualification. BC-B10 FAIL retained; DEV-001 applies, no safety acceptance. Neither installed fuse can be expected to clear faults at 0.200 A source limit; F2 10 A is not a qualified permanent coil fuse and exceeds nominal Mean Well 6.25 A output. F1 part/DC rating/inrush coordination and both holders remain open. Next: complete Circuit C reference and unpowered checks; resolve existing terminal identity discrepancy and protection review before further energized work. No motor or TB6600 authorization. BC-P07 remains PARTIAL. Disconnect Korad. Release NOT APPROVED.

### 3S. Circuit C physical connector discrepancy (2026-12-30)

Operator reports no J2/J6 on physical PCB. Active repository PCB layout contains both, with GND_FIELD on pin 2. Physical board revision/population and markings not yet reconciled. C01.1/.2 pending; no PASS/FAIL claimed. Remaining C01 tests limited to positively identified pins on isolated board. Reference V0.21 records layout positions; request photo or actual manufactured layout if uncertain.

**3S update (2026-12-30):** Operator confirms both J2 and J6 are present, resolving the reported absence. All BC-C01 tests remain pending results. No physical pin orientation verification, electrical test pass or energization approval inferred.

## 3T. BC-C01 unpowered PCB verification — reported PASS (2026-12-30)

Operator reports “5. BC-C01 — Unpowered verification - pass”. Interpret as aggregate PASS of all eight reinstated checks. No individual measurements or separate confirmation of setup supplied.

| Test | Expected criterion, aggregate reported matched | Status |
|---|---|---|
| BC-C01.1 | J_24V_INPUT1:2 to J2:2: Continuity (GND_FIELD) | PASS |
| BC-C01.2 | J_24V_INPUT1:2 to J6:2: Continuity (GND_FIELD) | PASS |
| BC-C01.3 | J_5V_INPUT1:2 to J13:3: Continuity (GND_LOGIC) | PASS |
| BC-C01.4 | J_5V_INPUT1:1 to J13:2: Continuity (+5V_CONTROL) | PASS |
| BC-C01.5 | J13:2 to J12_1:1: Continuity (+5V_CONTROL) | PASS |
| BC-C01.6 | J13:2 to J12_1:3: Continuity (+5V_CONTROL) | PASS |
| BC-C01.7 | J13:2 to J12_1:5: Continuity (+5V_CONTROL) | PASS |
| BC-C01.8 | J_24V_INPUT1:2 to J13:3: No sustained continuity (ground domains) | PASS |

Preliminary connector continuity and ground-domain separation checks only, no insulation withstand or powered validation. Next BC-C02A standalone NUCLEO USB source verification; carrier hookup pending separate review. No motor or field power authorization.

## 3U. BC-C02A standalone NUCLEO — rail checks reported PASS (2026-12-30)

Operator reports “BC-C02A — NUCLEO standalone verification - pass, as expected” and using CN6 to power PCB. Record aggregate PASS for nominal 3.3 V and 5 V output checks. Individual readings, actual test header, JP1 and JP5 settings not separately reported; configuration record remains pending. Manufacturer CN6 mapping confirmed in UM1724 Rev17 Table19 p.48 and §7.5.4. CN6 adopted as harness reference in V0.25; exact ground pin and wiring remain unverified. No carrier hookup/current-budget qualification or confirmation of energized carrier state. Next C02B isolated harness and resistance checks. No new safety or power-on approval.

**3U update (2026-12-30):** JP1 open confirmed by operator (BC-C02A.4-R1). No current measurement or JP5 position reported. 300 mA is the combined USB ceiling, not available carrier current. No additional electrical PASS claimed.

**3U current diagnostic (2026-12-30):** JP5 USB select mode confirmed by operator. Both 3.3 V and 5 V branch measurements reported as 00.0 microamp. Record raw observation, not verified zero consumption. Instrument jack/range, fuse, series path, rail voltage and C02B pre-power completion not established. Separate meter check proposed using existing 47 kΩ resistor and 5 V current-limited Korad, with no other circuit attached; nominal 106 µA. No new powered PCB test pass. Keep carrier disconnected pending review.

**Independent meter test update (2026-12-30):** Operator clarified PCB not powered during original zero readings and reports independent resistor test failed, .000. BC-C02-I-METER-01 FAIL recorded as instrument/setup diagnostic, not PCB failure. Actual resistor/source/range/wiring not separately confirmed; suspected current-input fuse is not confirmed. Manufacturer [IMT23002 manual](https://fra-connect.mo.cloudinary.net/PRODUCT/DOCUMENT/1887/User_manual_IMT23222.pdf) pp.4–6 specifies INPUT fuse 250 mA/600 V fast, 10 A fuse separate; confirm exact approved replacement if needed. No further carrier power until C02B review; current measurement remains unresolved.

**Fuse diagnostic update (2026-12-31):** Operator reports both meter fuses give a continuity beep. Record as observation (BC-C02-I-METER-02); whether tested individually out of circuit and actual resistance not stated. Independent current measurement FAIL remains unresolved. Compare known-load Korad current before/after insertion of DMM. No fuse replacement or PCB fault inferred.

**Known-load comparison (2026-12-31):** BC-C02-I-METER-03A direct load 0.009 A reported. BC-C02-I-METER-03B DMM .000 mA on 2m range; inconclusive because range unsuitable for baseline 9 mA, and Korad current after insertion not reported. Repeat 20 mA DC range with independent resistor load, no PCB connected. Prior instrument diagnostic remains open.

**Meter repeat (2026-12-31):** BC-C02-I-METER-03B-R1 display 0.00 mA reported. Requested 20 mA range inferred, not independently confirmed. Await actual Korad current with meter inserted; no instrument diagnosis yet. Previous direct load reading 0.009 A retained.

**Meter series-current result (2026-12-31):** Operator first states 0.02 A then corrects Korad reading to 0.000 A with DMM inserted; DMM 0.00 mA. Independent series test fails to establish expected current. Conditional on output ON and CV at configured voltage, the evidence points to an interrupted/high-resistance series path. Corrected reading retained; 0.02 A may have been the limit setting, not established. Exact fault unresolved. Check connections and compare alternate current jack/range only on the independent current-limited resistor circuit, no PCB connected. No carrier consumption evidence or power-on authorization.

**Alternate current-path comparison (2026-12-31):** Operator reports 0.009 A on Korad after requested DMM 10 A jack/range test (BC-C02-I-METER-04). Interpreted as matching resistor-only baseline; 10 A path conducts. In contrast INPUT path series test yielded 0.000 A on Korad. Assuming unchanged source/load and requested configuration, evidence localizes interruption to INPUT low-current path or its configuration/connection, not the common load or supply. Both fuses previously reported continuity, so precise defect not established. No DMM accuracy verification, no PCB fault or consumption inference. Remove suspect instrument from service pending qualified assessment. Use verified meter and/or suitable USB power meter; BC-C02B and budget gate remain open.

**Instrument recovery plan (2026-12-31):** Operator intends fuse replacement and purchase of a reliable multimeter. This is a planned corrective action, not verified repair or closure. Low-current-path fault remains open; use exact approved fuse and validate instrument before use. No new test result.

**Replacement meter functional check (2026-12-31):** Operator reports “Repeat Test 2 8.98 mA using UNU-T”. Record BC-C02-I-METER-05 preliminary PASS, consistent with prior Korad 0.009 A direct-load indication; no precision/accuracy conclusion from comparison with rounded nonconcurrent source reading. Model UT131D presumed, exact range and current source settings not separately confirmed. Schneider fault remains open. BC-C02B unpowered checks may resume after checking UNI-T voltage, resistance and continuity functions. No PCB current consumption evidence or carrier power-on authorization.

**BC-C02B partial result (2026-12-31):** Operator reports .1–.3 PASS and .5–.7 OL. Record six preliminary passes (continuity or no-low-resistance screening only); OL is out of selected range, not proof of infinite resistance, isolation withstand or valid rail routing. Unpowered isolated setup and UNI-T use assumed from preceding instructions; exact range, probe polarity, settling and basic meter cross-checks not separately reported. Next .4 all three disconnected wire pairs (W22–W23, W22–W24, W23–W24) must show no continuity; .8 confirm J_5V_INPUT1 disconnected and actual CN6 ground pin (6 or 7), with JP1 open and JP5 USB selection already reported, reconfirm if changed. USB current budget, sequencing/backfeed and protection review still required before carrier energization. Keep all power disconnected for remaining unpowered tests.

**BC-C02B.4 result (2026-12-31):** Operator reports PASS after instruction to check all three disconnected wire pairs W22–W23, W22–W24, W23–W24. Record aggregate preliminary PASS; individual readings and actual isolated setup not independently confirmed. Seven of eight C02B checks now reported PASS. C02B.8 remains open: confirm J_5V_INPUT1 disconnected and actual CN6 ground pin (6 or 7); JP1 open and JP5 USB selection previously reported. USB budget, sequencing/backfeed and protection review remain required before carrier energization. No change to other holds.

**BC-C02B.8 result (2026-12-31):** Operator reports CN6 pin 6 and J_5V_INPUT1 disconnected, labeling the message C02B.4. Interpreted as C02B.8 configuration closure, not a repeat isolation test. JP1 open and JP5 USB mode previously confirmed, assumed unchanged. W24 allocation CN6:6 -> J13:3 confirmed by operator. All eight C02B checks now recorded as preliminary PASS, with independent review pending. Next establish standalone NUCLEO USB baseline and carrier 3.3/5 V current budget, including regulator/upstream limits, transient margin, sequencing/backfeed and protection review. Keep carrier disconnected from NUCLEO and all sources until review; no new powered carrier or motor authorization.

**BC-C02-PB.1 partial result (2026-12-31):** Operator reports 46 mA. Assuming this is total standalone NUCLEO USB input current (not JP6 MCU-only current), difference to 300 mA ceiling is 254 mA at that observation, and nominal utilization 15.3%. No validated worst-case or spare rail capacity inferred. Record observation; PB.1 remains incomplete until measurement method, USB voltage, idle/observed maximum over stated interval, LD3 and normal enumeration confirmed. Carrier and all other circuits remain disconnected per procedure. PB.2 regulator/USB load budget, startup, sequencing/backfeed and protection review still open. No new carrier energization approval.

**BC-C02-PB.1 measurement method clarification (2026-12-31):** Operator reports modified USB cable with DMM in series in red conductor and red probe toward PC. Prior 46 mA retained, no new reading. Conditional on verified VBUS identity, intact other conductors, COM toward NUCLEO and correct DC current configuration, this is a total USB input-current measurement rather than JP6 MCU-only measurement. Modified cable is a deviation from planned data-pass-through meter method; do not authorize further powered use of exposed/unqualified wiring. Disconnect USB before changes; use intact cable and suitable data-pass-through meter or reviewed protected breakout. Actual instrument/range, insulation/strain relief, voltage at load, observation interval/maximum, LD3 and enumeration remain unconfirmed. Meter burden voltage can alter operating point. PB.1 remains incomplete; PB.2 and carrier power gate unchanged.

**BC-C02-PB.1 corrected observation (2026-12-31):** Operator corrects current to 57 mA and confirms protected USB breakout used. Supersedes 46 mA as the baseline and clarifies the test arrangement; previous entries preserved as history. Assuming total standalone USB VBUS current, utilization is 19% of 300 mA, nominal difference 243 mA (81%), and nominal input power 0.285 W at 5 V (voltage not measured/reported). Preliminary combined subtotal 63.14 mA (57 + 3.5 + 2.64 + approximately zero unloaded 5 V control branch), before additional GPIO/RTD bias/startup and margin; not a worst-case budget. Exact breakout, instrument/range, load-side USB voltage, idle versus maximum over observation interval, LD3 and normal USB enumeration remain unconfirmed. PB.1 remains incomplete and PB.2 review open. No carrier energization approval.

**BC-C02-PB.1 voltage and LED update (2026-12-31):** Operator reports LED 3 ON and USB voltage 5.04 V. Interpret LED 3 as LD3. Preliminary nominal-voltage and power-indication observations satisfactory. With corrected 57 mA, derived input power is 0.28728 W if measurements represent the same operating point; actual voltage probe location and concurrency not confirmed. 243 mA nominal difference to 300 mA ceiling unchanged, not a qualified available rail capacity. Confirm current stability and observed maximum over 30 s, normal USB enumeration/communication (e.g., working existing serial interface), and whether voltage was measured on the NUCLEO side of breakout with series meter in circuit. Keep carrier disconnected. PB.1 incomplete; PB.2 budget, sequencing/backfeed and protection review remain open; no powered carrier approval.

**BC-C02-PB.1 stability/instrument update (2026-12-31):** Operator reports stable current and USB tester used. Retain corrected 57 mA, 5.04 V and LD3 ON as reported evidence; no new numerical measurement. Record USB tester as latest instrument description; exact model, data pass-through capability, relationship to earlier protected breakout/series DMM arrangement, voltage sensing point, observation duration and observed min/max remain unspecified. Stability qualitatively satisfactory, not evidence of transient peak or confirmed 30 s maximum. Normal USB enumeration/communication remains to be demonstrated; confirm tester permits data communication and existing firmware serial response (no carrier attached). Nominal margin remains 243 mA conditional on 300 mA ceiling and 57 mA total USB draw. PB.1 incomplete; PB.2 budget, sequencing/backfeed and protection review remain open; no powered carrier approval.

**BC-C02-PB.1 instrument identification (2026-12-31):** Operator supplied [Amazon ASIN B07X3HST7V](https://www.amazon.com/dp/B07X3HST7V), KJ-KayJI 2-in-1 USB digital tester (J7-C per [third-party manual](https://manuals.plus/asin/B07X3HST7V)). Interpreted as identifying the tester already used; no new measurement or confirmation of physical model marking. Product voltage/current/power functions are relevant to baseline test; transparent USB data pass-through and low-current accuracy not established by reviewed listing. Verify normal USB enumeration and existing serial response through tester, with carrier disconnected. Previous corrected 57 mA, 5.04 V, stable current and LD3 ON retained. Observation interval/maximum, instrument uncertainty, budget/sequence review and carrier power gate remain open.

**BC-C02-PB.1 communication result (2026-12-31):** Operator reports PASS after requested M0 serial command check with standalone NUCLEO through USB tester. Treat as operator-reported functional communication PASS, not independently verified response text. Together with 57 mA stable, 5.04 V and LD3 ON, accept preliminary standalone baseline for PB.2 engineering review; formal observation duration/min/max and measurement uncertainty remain open. No startup or worst-case margin demonstrated. Next PB.2 carrier rail/GPIO load accounting, supply sequencing/backfeed and protection review. Carrier remains disconnected pending review; no power authorization. Historical partial records retained.

**PB.2 engineering review (2026-12-31):** PCB net review and manufacturer limits support conditional BC-C02-L1 rail-only test with all signal/field/driver harnesses removed and U11 inputs passively biased, see VTP. Planning allowance 20 mA gives 77 mA estimated combined total. No measured carrier current, no demonstrated startup peak or fault coordination. Physical assembly, resistor configuration and unpowered checks required before limited test. General integration hold remains.

**BC-C02-L1 grouped partial result (2026-12-31):** Operator reports 57.4 mA, 5.01 V, 3.3 V, stable and no abnormal heating. Interpret voltages as J13:2–3 and J13:1–3 respectively, pending confirmation. Both nominal rails and displayed current meet provisional diagnostic criteria. Difference from prior standalone baseline 57 mA is +0.4 mA (apparent incremental USB current, not a resolved measurement of PCB branch consumption; tester uncertainty/operating-point variation unknown). Nominal difference to 300 mA ceiling is 242.6 mA, not qualified spare rail capacity or transient margin. L1.1/.2/.3/.6 preliminary passes; stability qualitative only, 30 s/observed max and USB voltage not separately supplied; L1.5 communication and LD3 state pending. Confirm reviewed preparation (three U11 bias resistors, J13-only connection, all external power/signal/field/driver harnesses disconnected, no sustained near-short) and probe points. End test with USB disconnected. No L2 or field/motor power authorization until L1 closure and relevant review. No repetition of already satisfactory measurements solely for reporting cadence.

**BC-C02-L1 grouped closure (2026-12-31):** Operator reports preparation PASS, USB 5 V, 57.4 mA steady and 57.6 mA maximum observed, J13:1–3 3.3 V and J13:2–3 5.01 V, stable current, functional USB communication, LD3 ON and no abnormal heating. Accept preliminary L1 PASS for isolated logic-only scope; preparation PASS interpreted as all prescribed passive U11 bias and isolation checks completed. Prior partial records retained. Apparent incremental steady USB current +0.4 mA vs 57 mA standalone baseline; not a resolved carrier consumption measurement given tester uncertainty. Nominal margin to 300 mA ceiling at observed maximum 242.4 mA, not qualified spare rail capacity. Observation interval unreported; no demonstrated startup peak or formal 30 s qualification. Next L2 review actual firmware SPI pin mapping, startup/idle CS/SCK/MOSI states, GPIO budget and signal sequencing before connection; keep USB disconnected while changing wiring. No field, motor or heater approval and no new hardware design change.

**L1 configuration correction and duration closure (2026-12-31):** Operator confirms 30 s observation, then clarifies that the temporary bias resistors are not connected to the PCB at all. Treat earlier L1 preparation PASS as not establishing the proposed resistor configuration; record deviation from the test plan rather than a circuit failure. Retain 57.4 mA steady, 57.6 mA displayed maximum, USB 5 V, J13 3.3/5.01 V, stable current, functional USB communication, LD3 ON and no abnormal heating as operator-reported rail test evidence. L1 rail measurements satisfactory, full prescribed preparation not demonstrated. No damage or startup qualification inferred. No full L1 repeat solely for documentation; recheck current/rails in next reviewed configuration. Latest main head before this update 82be33d already contains PA4 GPIO_PIN_SET in main.c; .ioc lacks explicit PinState; build/flash of local binary unconfirmed. Prior reported e92989e commit not present in the currently read document state; preserve current main and do not reapply firmware changes without reconciliation.

**BC-C02-L2 result (2026-12-31):** Group FAIL: 60.8 mA steady/observed max and no abnormal heating, CS 3.29 V, SCK 1.27 V, all RTD? and RTDTEST commands no response. Build/flash and preparation blank. CS pull-up 47k previously proposed by operator, installation unconfirmed. L1 rail evidence unchanged. SCK reading not consistent with intended static idle low but DMM cannot resolve toggling or high impedance. Current source review at 138e2b7: SPI1 mode 1, AF5 PA5/6/7, PA4 initialized SET, USART2 115200, STEP commissioning enabled, motor/isolated diagnostic flags off, SIMULATION_MODE=1; HMI processes CR or LF-terminated commands. Actual flashed binary unknown. SPI HAL may leave peripheral disabled before first transaction; do not conclude short, clock activity or MAX31865 defect. Disconnect USB and remove carrier harnesses; next standalone UART regression using same tester, normal startup banner, '?' and 'M0' separately with CR termination, 115200 8N1/no flow control, correct ST-LINK virtual COM port. Record actual outputs and standalone PA5-to-GND idle voltage if safe access; if standalone fails, diagnose firmware/serial first; if passes, review unpowered J17 harness mapping and shorts before reconnecting. No firmware changes in this update. No field/motor or heater authorization.

**L2-D1 reset recovery (2026-12-31):** Operator reports no firmware changes, STM32 reset. Screenshots show simulated thermal messages, RTD? response config 0x00/SPI transfer OK, and RTDTEST failure with test=0x00/restored=0x00 (interleaved serial text). Command reception/dispatch now demonstrably functioning at least for these commands. Reset recovery root cause not established; concurrent UART logging may explain interleaving. Actual PCB connection state at time of screenshots not confirmed; preceding D1 procedure requested disconnected carrier. If standalone, failed write/read expected; if connected, SPI regression remains FAIL. No MAX31865 failure inferred. Confirm actual connection state before further diagnosis; if standalone, prepare reviewed L2 configuration with power off, verify wiring, CS pull-up and rails, and check communication with no field/motor/heater connections. No firmware changes or new power authorization.

**L2-D1 configuration clarification (2026-12-31):** Operator confirms PCB connected but not powered by Korad during reset recovery. Expected U11 logic supply through J13 3.3 V; no separate field or 5 V source required. Previous RTDTEST failure therefore remains a valid failed connected-interface observation subject to verifying actual U11 supply and harness. No new measurement. Next L2-D2: with USB unplugged, isolate J17 harness at both ends and verify end-to-end PA4→J17:3, PA5→:4, PA6→:2, PA7→:5, GND→:6; verify no continuity between isolated signal wires and inspect orientation. Verify actual CS pull-up 47k from J17:3 to J13:1 with power off, secure leads, check J13 and U11 VDD/DVDD rail continuity (prefer accessible C_VDD1/C_DVDD1 supply pads, not direct fine-pitch probing) and GND return. After satisfactory checks reassemble reviewed L2 configuration with J13 and J17 only, all other sources and devices absent. Measure voltage across accessible U11 decoupling capacitor pads only if insulated access is safe, or use verified rail test point, nominal 3.3 V; observe current below 100 mA and no heat/reset. Recheck CS idle, issue RTD? then RTDTEST once; stop on failure. If mapping and supply correct but test still fails, review STM32 SPI registers/clock waveforms using debugger or logic analyzer and component assembly before firmware changes. No further power if wiring uncertain. Korad, field/motor/heater remain disconnected. No new firmware changes.

**L2-D2 partial result (2026-12-31):** CS J17:3–6 3.3 V, USB current PASS reported without numerical value. Screenshots show RTD? config 0xFF / SPI transfer OK, RTDTEST abort initial 0xFF expected 0x00, and normal startup banner. Earlier 0x00 response did not establish device communication; new 0xFF also inconclusive as to root cause. RTDTEST aborted before writing. Remaining D2 checks: isolated J17 harness mapping/continuity and mutual isolation, especially MISO PA6 CN5:5→J17:2; U11 VDD/DVDD and ground continuity and actual supply voltage via safe accessible decoupling pads; CS resistor installation. Do not repeat commands until physical checks complete. Field, driver and heater remain disconnected. No firmware changes.

**L2-D2 wiring/power update (2026-12-31):** Operator reports section 2 wiring verification and section 3 power verification PASS in aggregate. Individual voltages/continuity readings unreported; J17:6 ground wire connection is queried, so do not assume installed. New screenshot shows RTD? 0x80 / SPI transfer OK, followed by RTDTEST initial=0x00, test=0x00, restored=0x00; FAIL. SPI device response still not established. W24 CN6:6→J13:3 already supplies common logic ground if intact; J17:6 should be connected to CN5:7 as documented short local signal return, especially with bench jumpers. CS pull-up to 3.3 V defines deselected state only; cannot replace ground return. With USB and all sources disconnected, verify J13:3↔J17:6 continuity and actual ground header identity before fitting extra same-domain return. Do not join GND_FIELD. Then retry register diagnostics with reviewed logic-only setup. If failure persists, diagnose signal waveforms/registers and PCB assembly; do not infer failed IC or qualify thermal control. No firmware changes.
