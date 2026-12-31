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

## 9. Temperature SPI and commissioning test extension (2026-12-20)

This addendum expands the plan without retroactively changing the original 2026-12-11 baseline.

1. With 24 V motor/field supplies and heater OFF, power the NUCLEO through USB and verify U11 MAX31865 3.3 V rail and CS idle HIGH.
2. With *all power removed*, verify continuity from STM32 PA4/PA5/PA6/PA7 to U11 SSOP-20 CS/SCLK/SDO/SDI (pins 16/15/17/14 respectively). Log measured resistance when available.
3. Configure STM32 SPI1 CPOL LOW, CPHA second edge (Mode 1), prescaler 256. Confirm regenerated source, rebuild/flash version, and PA4 default SET.
4. Execute the `RTD?` configuration-register read, followed by `RTDTEST`, which reads `0x00`, writes `0x10`, reads back, restores `0x00`, and verifies restoration. Acceptance for the digital register path: `initial=0x00, test=0x10, restored=0x00; PASS`. Fail-safe restoration and chip-select deassertion are required even if an SPI transaction fails.
5. Separately test the PT100 in its actual 3-wire configuration at J18: reference resistor, lead mapping, excitation, RTD conversion and temperature accuracy at controlled reference points, open/short sensor faults and recovery. No simulated temperature printout may be used as evidence of actual sensor measurement.
6. Retest SPI reliability through repeated read/write cycles and after reset, and capture actual traces if intermittent values reappear.
7. For TIM4/PB6, verify PWM Generation CH1 in the .ioc and generated code (`HAL_TIM_PWM_Init`, `TIM_OCMODE_PWM1`, `HAL_TIM_PWM_ConfigChannel`), then measure waveform with external loads safely disconnected.
8. E-stop button receipt alone is not acceptance; document contact ratings, NC contact release/press readings, safe power-removal architecture, fail-safe logic, and independent validation before any powered motion authorization.

**Release gate remains closed** until physical protection, all required I/O, powered motion safe stop, sensor faults, and machine validation have been completed and reviewed.


## 10. Pre-safety-commissioning motor-control verification extension (recorded 2026-12-25)

Document the operator's completed 8.17D bench checks in the VTL/VVR addenda. Before powering the motor, apply the following controlled gates; no electrical continuity measurement alone qualifies them:

1. Record assembled electrical configuration and actual source protections independently for TB6600 24 V, PCB `J_24V_INPUT1` 24 V field, PCB 5 V control and STM32 USB. Verify fuse DC breaking rating *and* coordination with source, conductor/connector rating, branch protection and manual-switch suitability for driver inrush.
2. Review and verify an independent hardware stopping/energy-isolation architecture appropriate to the bench risk; confirm ratings, means of actuation, contact behavior, reset/restart prevention and physical motor restraint. Do not equate an NC contact wired to PC817/PA0 with a hardware motor-power stop.
3. Verify E-stop NC contact continuity open/closed *and*, separately under a reviewed protected field-power setup, switched 24 V at J2, PC817 logic transfer to PA0, loss-of-power/broken-wire behavior and latched firmware fault recovery. Do not bypass `FAULT_ESTOP` to make the motor move.
4. Verify TB6600 actual optocoupler PUL/DIR/ENA input currents, voltage margins and pulse timing under controlled powered input conditions, then actual ENA enable/disable behavior; vendor/clone polarity cannot be assumed from connector labels.
5. For first authorized low-speed rotation, secure the motor, isolate mechanical drive, verify correct motor current setting and independent stop before applying driver power. Log motion, commanded/actual response, unintended motion, current and heating, and independent stop/restart results.
6. Mark tests blocked or pending until completed. Prior **OL** resistance readings are limited to basic no-short checks; no galvanic isolation rating or dielectric withstand is established.

**Status at this addendum:** all six J12_1-to-TB6600 signal connections continuity-checked; STM32 startup and E-stop-latched state observed; TB6600 motor power OFF and zero actual motor rotations. Release remains **NOT APPROVED**.

## 11. Bench contactor and operator-control prechecks (2026-12-28)

With all sources disconnected and components isolated from wiring, confirm physical labels and DMM continuity function before testing. These are preparatory checks for the A/B reference topology, not a safety qualification.

| ID | Check | Expected |
|---|---|---|
| BC-P01 | LC1D12BL identification and labels | Actual model, coil and terminal markings match documentation |
| BC-P02.1 | K1 de-energized 1L1–2T1 | OL / no continuity |
| BC-P02.2 | K1 de-energized 3L2–4T2 | OL / no continuity |
| BC-P02.3 | K1 de-energized 5L3–6T3 | OL / no continuity |
| BC-P03.1 | K1 de-energized 13–14 (NO auxiliary) | OL / no continuity |
| BC-P03.2 | K1 de-energized 21–22 (NC auxiliary) | Continuity |
| BC-P04 | S3 3–4 (actual markings; previously 13–14) | Released OL; pressed continuity; released again OL |
| BC-P05 | Each S2 NC block independently | Released continuity; latched pressed OL; mechanically released continuity |
| BC-P06 | Standalone K1 coil test | Separate reviewed procedure, protected current-limited supply and no driver connected; expected actuation/release; measure contact state only with meter circuit electrically isolated from power |
| BC-P07 | A/B wiring inspection | Unpowered continuity and configuration review before disconnected-driver tests BC-B01…B11 |

Confirm actual contact-block markings before testing. Motor power remains OFF. Known design limitations in reference schematics require resolution before motion authorization.

### BC-P06 — standalone coil activation procedure (2026-12-29)

Secure K1 on a suitable nonconductive bench support. Verify model LC1D12BL, 24 V DC coil and physical A1+/A2− markings. Use only a verified isolated current-limited Korad output; disconnect the PCB, USB, TB6600, Mean Well and other wiring from this test circuit. No main/auxiliary pole is connected to external power. Set 24.0 V DC and a proposed 0.20 A current limit with output disabled; secure correctly sized insulated conductors to A1 (+) and A2 (−). Integrated suppression is included; no external D1. Enable the output briefly, observe one clean pull-in, record voltage/current/CV or CC mode; nominal coil draw approximately 0.10 A at 20 °C (2.4 W / 24 V), not a precise pass band. Stop immediately for chatter, CC operation, unexpected current, heating or failed actuation. Switch output off and confirm release; repeat up to three cycles if normal. Record actual observations. No probing or rewiring while energized in this initial subtest. Energized dry-contact state testing may follow under a separately controlled setup with meter electrically isolated from coil power and all contacts free of external sources. No motor or safety approval follows from coil operation.

Manufacturer references: [LC1D12BL](https://shop.se.com/pro/ae/en/product/lc1d12bl-contactor-tesys-deca-3p-3no-ac-3-3e-440v-12a-24v-dc-low-consumption-coil-screw-clamp-terminals/), [DC coil polarity](https://www.se.com/us/en/faqs/FA107525/). The 0.20 A current limit is an engineering test setting, not a manufacturer rating or branch fuse approval.

### BC-P06B — isolated dry-contact transfer precheck (2026-12-29)

Purpose: verify electrical state changes of each main and auxiliary pole, not merely audible coil actuation. Keep K1 securely mounted; only coil A1/A2 may be connected to the isolated Korad supply (24 V, proposed 0.20 A limit). PCB, USB, TB6600, Mean Well and all other wiring remain disconnected. All contact terminals must be free of external power/wiring; verify absence of voltage and separation from coil supply before using continuity mode. Use insulated secure meter clips, not hand-held probes while energized. With output off, attach DMM across one dry contact pair; observe continuity state with output off, then briefly on, then off again. Switch output off and verify de-energized before moving clips to the next pair. Do not connect any powered circuit to the DMM in continuity mode. If suitable secure clips or verified isolation are unavailable, defer this test.

| Pair | OFF initial | ON | OFF again |
|---|---|---|---|
| 1L1–2T1 | OL | Continuity | OL |
| 3L2–4T2 | OL | Continuity | OL |
| 5L3–6T3 | OL | Continuity | OL |
| 13–14 | OL | Continuity | OL |
| 21–22 | Continuity | OL | Continuity |

Report all actual states and any abnormal behavior. Stop for unexpected states, chatter or CC operation. Basic dry-contact transfer only; no contact-load rating, switching time, fault detection, DC inrush or safety approval. No motor power.

### BC-P06B diagnostic hold (2026-12-29)

Reported 3L2–4T2 energized reading 256/no beep is a failed preliminary criterion, not proof of device defect. With all contact terminals isolated, output off and absence of voltage verified, check meter mode/units, shorted-lead baseline and secure clip contact at correct terminals. If safe isolation and clips are available, repeat comparative resistance measurements on 1L1–2T1 and 3L2–4T2 using coil-only power, switching off before moving clips or changing mode. Record exact units and readings. Do not open, abrade or modify contacts. [Schneider FAQ FA344240](https://www.se.com/us/en/faqs/FA344240/) recommends load testing rather than digital-meter acceptance of contactors; revise final acceptance procedure using manufacturer/supplier guidance. No improvised mains or driver load tests. Keep K1 integration on hold until discrepancy and appropriate contact verification are resolved.

### BC-P06B disposition update (2026-12-29)

BC-P06B-R1 operator correction attributes initial anomaly to loose probing and reports PASS. The historical diagnostic hold above is superseded for unpowered Circuit B preparation; loaded verification and all safety gates remain open. Secure clips and correct terminal contact are mandatory for repeatable measurements.

### BC-P07 — unpowered Circuit B preparation (2026-12-29)

Use [reference schematics V0.4](../../development/reference_schematics.md#b--emergency-stop-and-relay-control), W10–W16. Disconnect every power source including Korad, Mean Well and USB, verify absence of voltage, and leave all main poles, TB6600 and Circuit C unwired for this test. Secure K1/S2/S3 on suitable supports. Confirm labels, coil voltage/polarity, chosen S2 NC block terminals and suitable conductor sizes/terminations. Use rated junction terminals where a branch is required; do not assume two conductors are permitted in a clamp. Wire the control path only with power removed. If F2/FH2 are not available, leave their positions open and supply leads disconnected; no bypass. Inspect each connection against the reference, use isolated point-to-point continuity checks, inspect for unintended shorts and exposed copper. Verify the second S2 NC block is electrically separate and left unwired. Confirm S2 and S3 contact behavior as appropriate without energizing the assembly. Before a powered test, review actual control-contact DC ratings, fuse/protection and current-limited laboratory test supply arrangement; no motor/driver connection, no mains work and no assumption that the permanent PSU protection is qualified.

### BC-P05-R1 — actual S2 contact configuration retest (2026-12-29)

Supersedes earlier two-NC assumption and second-NC instruction in BC-P07. With all supplies disconnected, both blocks isolated and absence of voltage verified, measure 11–12 and 23–24 independently in released, latched and twist-released states. Expected conventional marking behavior: 11–12 continuity/OL/continuity; 23–24 OL/continuity/OL. Record actual states and physical markings. If confirmed, reserve 11–12 for Circuit B (W11/W12/W13, [reference V0.4](../../development/reference_schematics.md)); leave 23–24 disconnected. Review a suitable second NC block/device for Circuit C; never treat an NO block as an NC. Positive-opening and ratings remain unverified. No energization before retest and prerequisites.

### BC-P07A — unpowered path checks (2026-12-29)

Disconnect all supplies physically, verify absence of voltage, and leave all main poles, PCB and TB6600 unwired. Complete BC-P05-R1 on isolated S2 contacts before reconnecting; leave 23–24 unused. Inspect W11–W16 per reference V0.4, secure junctions, terminations, mounting and absence of exposed copper. Check continuity between S2:11 (downstream side of F2) and K1:A1 with K1 de-energized: S2 released/S3 released = OL; S2 released/S3 held = continuity; S2 latched/S3 held = OL; S2 twist-released/S3 released = OL. Check K1:A2 to disconnected supply return lead = continuity. Use secure probes; do not measure across powered circuits. Record actual states, F2/FH2 part and installation status, wire size and mounting. These checks do not prove holding operation or safety performance. If protection missing, leave F2 position open and both supply leads disconnected. No power until review of protection and control-contact ratings.

### Control-only power test gate (2026-12-29)

BC-P05-R1 and BC-P07A reported PASS; F2 reported 5 A. This is not the selected permanent control fuse. Verify fuse DC voltage and breaking rating, holder, wire/termination and secure mounting; verify actual S2 NC, S3 and K1 AUX ratings for switching the 24 V DC suppressed coil. Check coil markings (BC-P01) and suitability of isolated current-limited lab output. Before authorizing powered tests, review these items and establish that the supply's 0.200 A limit and actual wiring are suitable for the temporary coil-only test; do not rely on a 5 A fuse to clear a 0.200 A fault. Retain appropriate branch protection. Once reviewed, use Korad 24 V / 0.200 A only, output OFF while connecting through F2 and return per reference V0.5; all main poles, 23–24, PCB, USB, TB6600 and Mean Well disconnected. Execute BC-B01…B05 first: initial output ON with E-stop and reset released, K1 OFF; press reset, K1 ON; release reset, K1 held; press E-stop, K1 drops; twist-release E-stop with reset released, K1 stays OFF. Record observations and supply current/mode; stop on unexpected operation, CC, heating or chatter. These are control-only functional checks, not a validated safety function; known restart hazards and remaining tests must be addressed before motion.

### S2 rating clarification (2026-12-29)

Operator reports 5 A DC-13, provisionally at 24 V. Independent manufacturer verification pending. Before initial coil-only functional checks BC-B01…B05, confirm the rating is applicable at 24 V and that all control contacts, holder, wiring and mounting are suitable for the isolated current-limited test. Test conditions and restrictions from the preceding control-only gate remain in force. F2 5 A / 32 V DC is not qualified permanent protection; it will not clear a fault limited to 0.200 A. No TB6600, Mean Well, PCB, USB, or main pole power during this test. No test result or safety qualification inferred from rating report.

### BC-B06 and BC-B07 — next control-only functional checks (2026-12-29)

BC-B01…B05 reported PASS. Maintain existing reviewed isolated Korad 24 V / 0.200 A coil-only setup, with main poles, unused S2 NO contact, Mean Well, PCB, USB and TB6600 disconnected. Do not change wiring. Confirm protection and mounting prerequisites remain satisfied; stop for unexpected behavior, CC, heating or chatter.

- BC-B06: with K1 OFF, latch S2 E-STOP, then press and release S3 RESET. K1 must remain OFF throughout. Release S3 before twist-releasing S2; K1 must stay OFF.
- BC-B07: with S2 released, press and release S3 to establish K1 holding. Switch Korad output OFF and verify K1 releases. With S3 released and S2 released, restore Korad output. K1 must remain OFF until a fresh deliberate RESET. Record actual states and any unexpected behavior. Do not hold RESET during restoration in this test.

Switch Korad output OFF and disconnect after testing. BC-B08…B11 are separate pending cases; no power rewiring or motor connection authorized. Normal restart behavior does not resolve the held/stuck-reset limitation.

### BC-B08 and BC-B09 — open-circuit fault checks (2026-12-29)

BC-B01…B07 reported PASS. Only perform further checks if existing isolated Korad 24 V / 0.200 A coil-only setup and protection/mounting prerequisites remain satisfied. All main poles, unused S2 NO contact, Mean Well, PCB, USB and TB6600 disconnected throughout. Output OFF, physically disconnect supply and verify absence of voltage before every wiring change or fuse removal. No live rewiring. Secure/insulate loose ends and any exposed holder terminals with suitable rated insulated terminals/covers; if safe setup unavailable, defer. Do not short or bypass protective devices.

- BC-B08: isolate power; disconnect W11 from S2:11 and safely secure and insulate the disconnected feed end. Restore isolated Korad power; with E-stop released, press/release RESET. Expected K1 remains OFF. Output OFF, disconnect supply, verify absence of voltage before restoring W11. Inspect and recheck normal reset/stop sequence before next fault case.
- BC-B09: isolate power; remove F2 from its holder. Ensure holder is safe to energize open with no exposed live conductors. Restore isolated Korad power; with E-stop released, press/release RESET. Expected K1 remains OFF. Output OFF, disconnect supply and verify absence of voltage before reinstalling F2. Inspect restored wiring/fuse and confirm normal reset and stop only if prerequisites still satisfied.

Record actual K1 behavior in both fault conditions and after restoration. These cases simulate pre-existing open circuits, not opening live wiring or proving dynamic fault reaction. Stop for unexpected operation, CC, heating or chatter. Switch output OFF and disconnect after testing. No motor connection or permanent protection approval.

### BC-B10 — held RESET diagnostic (2026-12-29)

BC-B01…B09 reported PASS. This test intentionally characterizes a known restart-prevention deficiency, not an acceptance test of emergency stopping. Perform only with the secure, reviewed isolated Korad 24 V / 0.200 A coil-only setup and all main poles, unused S2 NO contact, Mean Well, PCB, USB and TB6600 disconnected. No wiring changes or simulated shorts. If prerequisites cannot be confirmed, defer.

With RESET released and K1 OFF, latch S2 E-STOP. Press and hold S3 RESET; verify K1 stays OFF. While still holding S3, release S2. Observe whether K1 energizes. If K1 energizes, the known limitation is confirmed and the monitored-reset safety objective FAILS. Release S3, press S2 to de-energize K1 and turn off/disconnect Korad. Stop immediately for unexpected operation, heating, chatter or CC. Record observations; do not infer safety acceptance if K1 unexpectedly stays OFF; investigate. Do not reproduce with motor power connected. BC-B11 deferred to separate reviewed Circuit A harmless-load evaluation or design analysis, without motor/driver connection. Resolve restart prevention, contactor fault detection, protection and all other safety holds before any powered motion.

### BC-B10 disposition and next design review (2026-12-29)

Operator reports “pass” against predicted diagnostic behavior. Treat as provisional confirmation of re-energization, not safety acceptance; obtain explicit K1 ON/OFF state at E-stop release while RESET held. No need to repeat energized test solely for clarification. Review monitored reset, restart interlock, S1 cycling and contactor fault detection with risk-appropriate independent hardware before powered motion. Define acceptance criteria and rerun affected tests after design revision, including held/stuck reset across E-stop release and power restoration. BC-B11 remains deferred; no motor/driver connection authorized. Switch off and disconnect Korad.

### BC-B10 confirmed outcome and redesign acceptance (2026-12-29)

Operator explicitly confirms K1 ON at E-stop release with RESET held. No repeat required. RST-01 open. For a reviewed revised architecture, require K1 to stay OFF when RESET is already held at E-stop release or supply restoration, remain OFF after RESET is released without a fresh valid reset sequence, and energize only on an intentional reset satisfying the selected device's documented monitoring sequence and all stop/feedback permissives. Reset must not initiate motion; application START separate. Re-run applicable normal, open-circuit and restart tests; evaluate feedback and S1 cycling as required by risk assessment. No acceptance or hardware selection implied. Motor power remains OFF.

### DEV-001 — Next Circuit A activities (2026-12-29)

Production restart-prevention redesign deferred per [ADR-007](../../development/adr/ADR-007.md). BC-B10 remains FAIL. Begin with all power physically isolated, stored energy discharged, and TB6600/motor disconnected. Inspect actual F1 and holder identification, S1 marking/rating, K1 main contact pole allocation, conductor sizes, termination security and polarity against Circuit A reference. Check isolated point-to-point continuity and absence of unintended shorts, with appropriate isolation of devices. Do not treat a continuity result as DC load qualification. Plan a separate current-limited harmless-load evaluation for switching and BC-B11; select and review load, supply, protection and component ratings before energization. Existing motor power hold remains; no further energized test authorized by this plan entry. Any guarded uncoupled bare-motor test requires separate reviewed risk assessment, test procedure and satisfaction of pre-power gates. No P1 criteria waived.

### BC-A01 — Circuit A unpowered assembly and path inspection (2026-12-29)

Use [reference V0.14](../../development/reference_schematics.md#a--motor-power-and-protection). Turn off and physically isolate all supplies (including Mean Well AC input, without opening mains wiring, Korad and USB); verify absence of DC voltage and stored energy before touching conductors. Leave TB6600, motor and PCB disconnected. Secure and insulate loose source/output conductors. Retain Circuit B wiring unpowered. Identify F1 actual rating/part and holder, S1 marking and DC rating, K1 physical coil marking and candidate main pole 1L1/2T1, wire size and secure terminations. Existing 10 A / 32 V DC F1 and 5 A candidate must not be confused; neither is qualified for the motor load. Assemble/inspect W01…W05 only as a disconnected, unpowered path; use rated terminals and no exposed copper. Do not bridge K1 or connect W06…W09. Candidate single pole is for unpowered evaluation only; final DC configuration remains open.

With F1 installed and K1 de-energized, measure isolated continuity: (1) across F1: continuity; (2) F1 input to K1:1L1, S1 OFF: OL; (3) same points, S1 ON: continuity; (4) K1:1L1 to 2T1: OL; (5) K1:2T1 to disconnected driver V+ lead end: continuity; (6) disconnected supply 0 V lead end to disconnected driver V- lead end: continuity; (7) isolated Circuit A positive feed and outgoing positive lead each to return: OL (all devices and Circuit B feed isolated from Circuit A, no intentional load). If A/B share feed terminals, isolate A at the source junction before measurement; do not infer a short from a connected coil path. Record each state and visual checks; restore S1 OFF. Do not force K1 manually. No powered testing in BC-A01. Subsequent harmless-load test requires separate reviewed test configuration, actual ratings and protection. DEV-001 applies; no motor power authorization.

### BC-A02 — isolated harmless-load evaluation preparation (2026-12-29)

BC-A01.1…A01.7 reported PASS. Before proceeding, record actual installed F1 and holder identification/rating, conductor cross-section and secure mounting/termination. Identify available low-energy resistive dummy load (candidate 1 kΩ, at least 2 W at 24 V, approximately 24 mA and 0.576 W; or documented compatible 24 V indicator with suitable current and inrush). Verify actual part and load suitability, safe mounting and temperature, DC contact ratings for this test, suitable current-limited isolated supply, branch protection and output capacitance. A proposed Korad 24 V / 0.2 A arrangement could support the previously measured ~0.110 A coil plus 0.024 A nominal resistor load; verify actual current/inrush and source suitability before use. F1/F2 oversized relative to the lab current limit and not relied upon for fault clearing. All changes isolated, no Mean Well, TB6600, motor, PCB or USB connected. No live rewiring. Define reviewed wiring and acceptance before power-on. Planned checks: output voltage under dummy load with K1 OFF/ON, S1 OFF/ON, E-stop drop and release, and BC-B11 S1 cycle (expected known restart limitation, not safety pass). Resistive low-current results cannot qualify DC capacitive switching, full-load motor supply or protection. Do not energize under this preparation entry. Motor hold unchanged.

### BC-A02 combined A+B pre-power review and planned functional sequence (2026-12-30)

See [reference V0.17](../../development/reference_schematics.md#bc-a02--ab-dummy-load-test-configuration-proposed-not-authorized-for-energization). Before any energization, confirm actual terminal markings/contact behavior of S2/S3/K1 (identity hold), F1/F2 and holder rating/identification, conductor size and mounting/terminations, suitable rated resistor or indicator, and reviewed contact ratings, lab source and protection. Verify all other supplies physically isolated, absence of voltage before wiring, and no TB6600, motor, PCB or USB connected. Use a rated junction for positive/return branching, not improvised connections. Proposed Korad 24 V / 0.200 A, 1 kΩ ≥2 W load. No power-on under this entry until prerequisites reviewed and met. With the reviewed configuration, DC voltmeter across dummy load (W04/W05), nominal off ~0 V, on ~24 V; record actual values and supply current/mode. Define quantitative voltage tolerance after confirming source accuracy and load. Planned states: initial S1 OFF and K1 OFF; S1 ON with K1 OFF (load off); fresh RESET with E-stop released (load on); release RESET (holds); E-stop press (load off); E-stop release with RESET released (load off); fresh RESET (load on); S1 OFF (load off, K1 remains on); S1 ON while K1 held (load on, BC-B11 restart limitation diagnostic only, not safety acceptance); E-stop press and power off/disconnect. Stop on unexpected operation, heating, chatter or CC. Test plan only, no results claimed. DEV-001 applies; no motor approval.

### BC-A02 — initial 47 kΩ voltage-check variant (2026-12-30)

Operator proposes 47 kΩ and subsequently reports ready. Reference V0.18 shows this candidate (≥0.25 W, suitable voltage rating). At 24 V, nominal load current 0.511 mA, dissipation 0.0123 W; approximate combined current 110.5 mA using previously observed coil current. This supersedes the 1 kΩ candidate for the initial voltage-state check only. No minimum-load/contact reliability or driver-load qualification. Confirm actual resistor and power/voltage ratings, safe mounting, terminal identities/contact types, actual protection and supply suitability under the existing pre-power gate before any energization. Keep all other supplies, PCB, driver and motor physically disconnected. With reviewed setup and output off, attach DMM in DC volts across Rtest (W04/W05); use suitably insulated fixed connections, no live rewiring. Set Korad 24 V / 0.200 A; normal sequence A02.1–A02.8 and BC-B11 as previously planned, recording actual voltage, current/mode and K1 state. Expected voltage near zero when open, near measured supply voltage when closed; investigate deviations or intermittent readings rather than assuming contact failure from a single low-current test. BC-B11 is a diagnostic of a known limitation, not a safety pass. End by pressing E-stop and switching off/disconnecting Korad. No result or authorization claimed by readiness report.

### BC-A02 disposition and next activity (2026-12-30)

BC-A02.1…A02.8 aggregate operator PASS reported; BC-B11 diagnostic individual state not separately supplied. Actual F1 3 A; F2 10 A / 32 V DC. These ratings supersede previous reports but do not qualify protection. Obtain actual F1 DC voltage/breaking rating and both part/holder identities; review F2 sizing for coil branch and source fault-current coordination, driver input inrush and DC switching. Resolve terminal identification. No further energized work under this disposition. Next: reconcile actual KiCad connector pinout and physical markings for Circuit C, document isolated power/return domains and signals, prepare unpowered continuity checks and reviewed monitoring solution. Keep all sources isolated, TB6600/motor disconnected; no bypass of FAULT_ESTOP. DEV-001 and P1 gates unchanged.

### BC-C01 — Circuit C unpowered connector and power-net verification (2026-12-30)

Use reference V0.20. Turn off and physically disconnect Korad, Mean Well, PC USB and any external supplies. Verify absence of DC voltage and stored energy. Disconnect carrier MCU harness and all external devices (TB6600, motor, sensors, power feeds); isolate loose ends. Identify physical pin 1 on J_24V_INPUT1, J_5V_INPUT1, J13, J12_1, J2, J6, J18 and J14/J15/J17 using silkscreen/pad markings or reviewed board layout; do not assume left-to-right orientation. Do not probe adjacent fine-pitch IC pins. Use DMM continuity only when de-energized. If connector numbering is unclear, stop that measurement and document the uncertainty.

| ID | Isolated measurement | Expected |
|---|---|---|
| BC-C01.1 | J_24V_INPUT1:2 to J2:2 | Continuity (GND_FIELD) |
| BC-C01.2 | J_24V_INPUT1:2 to J6:2 | Continuity (GND_FIELD) |
| BC-C01.3 | J_5V_INPUT1:2 to J13:3 | Continuity (GND_LOGIC) |
| BC-C01.4 | J_5V_INPUT1:1 to J13:2 | Continuity (+5V_CONTROL) |
| BC-C01.5 | J13:2 to J12_1:1 | Continuity (+5V_CONTROL) |
| BC-C01.6 | J13:2 to J12_1:3 | Continuity (+5V_CONTROL) |
| BC-C01.7 | J13:2 to J12_1:5 | Continuity (+5V_CONTROL) |
| BC-C01.8 | J_24V_INPUT1:2 to J13:3 | No sustained continuity between isolated ground domains |

For C01.8, record resistance/OL after settling if continuity mode is ambiguous; no fixed resistance threshold or insulation withstand approval. If any unexpected continuity/open path or polarity ambiguity appears, stop and investigate before applying power. These are schematic-net continuity checks on a bare isolated board, not full PCB verification. Do not connect sensor or driver, energize or bridge grounds. Actual NUCLEO harness and 5 V source, sensor lead allocation, J2 monitoring design, existing A/B protection and terminal identity review remain open; no additional powered test until reviewed. No firmware or KiCad changes. Record each result in the verification log/report when reported.

### BC-C01 connector identification exception (2026-12-30)

Operator reports J2/J6 absent. Hold C01.1/.2 pending physical revision/footprint reconciliation using reference V0.21. Do not mark PASS or FAIL from absence of labels. Other C01 checks may proceed on positively identified pins only with all supplies and harnesses physically disconnected. Optional additional ground-net continuity to identified U21:2 may be recorded separately, but cannot establish continuity to J2/J6. No energization until pre-power review.

**BC-C01 reinstatement (2026-12-30):** Operator confirms J2 and J6 present. The preceding connector absence exception is superseded; perform original C01.1–.8 under the original isolation and pin identification conditions. No results yet reported.

### BC-C01 disposition and BC-C02A — standalone NUCLEO USB supply check (2026-12-30)

BC-C01.1–.8 aggregate operator PASS reported; see VTL/VVR. No full isolation or safety qualification. For C02A, disconnect SWEXAI-CTRL, all external harnesses, Korad, Mean Well, TB6600 and motor from NUCLEO. Confirm actual MB1136 NUCLEO-F446RE and pin numbering. With USB disconnected, inspect JP5 (USB position 1–2) and JP1 (record fitted or open; do not change blindly); verify against [ST UM1724 Rev 17](https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf) sections 7.5.1, 7.5.4 and Table 29. Attach insulated DMM connections with power off, DC voltage mode; use PC USB only. C02A.1 measure CN7:16 to CN7:20, nominal 3.3 V; C02A.2 measure CN7:18 to CN7:20, nominal 5 V. Record actual voltages, jumper configuration and LD3 state. Unplug USB before moving connections. Stop on abnormal voltage, failed power indication, heating or uncertain pin identification. Approximate nominal values are diagnostic expectations, not formal tolerance qualification. No current-mode probing across supply. This check is on unmodified standalone NUCLEO only and does not authorize powering carrier or motor. C02B requires review of actual carrier power-net resistance/shorts, harness, 3.3/5 V current budget (USB total 300 mA max JP1 open, 100 mA max fitted), sequencing/backfeed and protection before connection; no second 5 V source. A/B isolation and safety holds unchanged.

**C02 configuration decision (2026-12-30):** Owner accepts [ADR-009](../../development/adr/ADR-009.md). Normal logic path J13 only, alternate J_5V_INPUT1 disconnected. C02A standalone rail checks next; C02B review gate unchanged. This is a configuration decision, not a result.

### BC-C02B — CN6 harness and carrier pre-power checks (2026-12-30)

C02A standalone rail checks reported PASS; actual JP1/JP5 positions pending. User reports CN6 in use. [ST UM1724 Rev 17](https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf) Table 19 p.48 and §7.5.4 p.23 confirm CN6:4 3.3 V, :5 5 V, :6/:7 GND. Supersede CN7 harness proposal with CN6 as current reference. Keep USB, Korad, Mean Well, TB6600, motor and all other harnesses disconnected. Verify absence of voltage. Remove three-wire power harness at both ends, test end-to-end continuity by identified connector positions; confirm all three wires mutually isolated. On isolated carrier measure settled resistance across J13:1–3, :2–3, :1–2; record actual values (capacitor charging/semiconductor paths possible; no arbitrary resistance PASS threshold). Stop if near-zero sustained resistance or unclear pin identification. No powered carrier test under this step.

| ID | Test | Criterion |
|---|---|---|
| BC-C02B.1 | W22: CN6:4 end to J13:1 end | Continuity |
| BC-C02B.2 | W23: CN6:5 end to J13:2 end | Continuity |
| BC-C02B.3 | W24: actual CN6:6 or :7 end to J13:3 end | Continuity; record ground pin |
| BC-C02B.4 | All three isolated wire pairs | No continuity between wires |
| BC-C02B.5 | Isolated carrier J13:1 to :3 | Record settled resistance |
| BC-C02B.6 | Isolated carrier J13:2 to :3 | Record settled resistance |
| BC-C02B.7 | Isolated carrier J13:1 to :2 | Record settled resistance |
| BC-C02B.8 | JP1, JP5, J_5V_INPUT1 | Record actual settings; alternate input disconnected |

Review measured resistance, actual NUCLEO total available current, regulator and carrier peak/static consumption, sequencing/backfeed, protection and harness before any powered carrier check. J_5V_INPUT1 remains unused. Motor/field power hold unchanged.

### C02 current measurement preparation (2026-12-30)

JP1 open reported. ST UM1724 Rev 17 §7.5.1 Table 6 and §7.8 confirm 300 mA total USB ceiling after enumeration and JP6 IDD measures only target MCU current, not USB total. For standalone baseline, use a suitable data-pass-through inline USB current meter between PC and NUCLEO CN1 with carrier and all other harnesses disconnected, JP5 verified USB position and normal enumeration. Record voltage, idle current and relevant operating state; ordinary meters may miss transient peaks. Later, after C02B unpowered harness/resistance and current-budget review, measure combined USB current, and optionally measure carrier branch currents using a suitably fused DMM in series with W23 (5 V) or W22 (3.3 V), preserving other supply/ground wiring. Disconnect USB before every change, start on suitable high DC current range, observe burden voltage/rating and verify rail voltages; never put ammeter across a rail and ground. Do not remove JP6 for this total-current check. A/B, field, driver and external devices remain disconnected. No new carrier power-on authorization. Current measurement does not establish worst-case peak budget by itself.

### Independent current-path comparison (2026-12-31)

Operator reports both DMM fuses beep. With meter fully reassembled and all other circuits isolated, verify available resistor resistance and rating while unpowered. Candidate previously used 100 Ω, at least 0.25 W; Korad 1.00 V, 0.020 A limit, nominal 10 mA/0.01 W. First connect resistor alone to Korad with output OFF; enable and record voltage, current and CV/CC. Disable and disconnect output before modifying wiring. Insert DMM in series (INPUT red, COM black, 20 mA DC range, HOLD off), re-enable and record both displays. Slight current reduction from burden voltage is possible. If source current falls to zero, investigate open series path including jacks/leads/fuse contacts; if source current remains near expected while meter shows zero, investigate range/display or meter electronics. No live rewiring, ammeter across source, or open-meter powered test. If malfunction persists remove from service pending qualified assessment. Do not infer carrier consumption. C02B pre-power gate unchanged.

**Current-path diagnostic disposition (2026-12-31):** 10 A path reported conducting at baseline 0.009 A; low-current INPUT path unresolved. Do not rely on suspect meter for commissioning or safety measurements pending qualified assessment. Continue BC-C02B with a verified instrument. Prefer a data-pass-through USB power meter for standalone and (after reviewed hookup) combined USB current, or a separately reviewed calibrated shunt/voltage measurement with a known-good voltmeter. A conducting 10 A path does not prove accuracy/resolution. No additional energized carrier work under this disposition.

**Replacement instrument disposition (2026-12-31):** UNI-T independent series-current check reported 8.98 mA; preliminary current function PASS near 9 mA. Confirm meter identity and suitable function/range for each measurement; independently check voltage with known Korad voltage, resistance with known isolated resistor, and continuity with probe short/open. Resume BC-C02B unpowered measurements once these basic checks are satisfactory. Move red probe to voltage/resistance input and select appropriate function before voltage/resistance checks, with source disconnected during changes. No powered carrier test until existing power-budget and harness review gate is met. Schneider remains out of service pending qualified assessment and successful retest.

### BC-C02-PB — logic power budget review (2026-12-31)

ST [UM1724 Rev 17](https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf), p.21 Table 6: 300 mA maximum total USB current after successful enumeration with JP1 open; includes ST-LINK, target MCU and extensions. Before enumeration only ST-LINK powered. No assumption of available margin.

Preliminary inspection of PCB footprint pads and BOM at becc1a3: eight 10 kΩ pull-ups R4/R5/R7/R9/R11/R13/R15/R17 on +3V3 draw 8 x 3.3/10000 = 2.64 mA nominal when all held low. U11 MAX31865 VDD/DVDD on +3V3: [datasheet Rev 3](https://www.analog.com/media/en/technical-documentation/data-sheets/MAX31865.pdf), pp.3–4, 3 mA max shutdown, 3.5 mA max active with bias unloaded and no communication; separately account for RTD bias load, active communication, possible extra 0.4 mA condition, tolerance and transient effects. +5V_CONTROL pads at J12_1/J12_2 positive terminals and J13/J_5V_INPUT1 supply connectors; no other direct +5V_CONTROL load in layout, so expected near-zero steady current for that rail with driver disconnected, not guaranteed or measured. ULN2803 input currents and output-opto LED currents driven by MCU GPIO belong in later integrated budget. Verify assembled board, logic input states (including MAX31865 CS/SDI/SCLK), regulator capacity and sequencing/backfeed before energizing. No worst-case claim.

**BC-C02-PB.1 — standalone USB baseline:** Keep carrier and every other external circuit disconnected. JP1 open, JP5 USB, JP6 fitted. Insert a suitable data-pass-through USB power meter between host PC and NUCLEO CN1 with power disconnected. Connect and confirm LD3 on and normal USB enumeration. Record USB voltage and current at firmware idle, observed maximum and observation period (e.g. 30 s; not a transient-peak guarantee). Stop on abnormal voltage, failed enumeration or heating. If no suitable meter, do not cut USB cable or put DMM across USB power; baseline remains pending until a reviewed alternative is available. BC-C02-PB.2: review standalone measured baseline plus separately estimated incremental carrier loads against 300 mA total, 3.3 V regulator and thermal margin, startup and GPIO/backfeed behavior; no approval from idle measurement alone. Subsequent actual combined/branch current verification only following review. No new test outcome recorded.

### BC-C02-PB.2 — restricted logic-only review (2026-12-31)

Reviewed actual Rev0.1 PCB footprint/pad nets at 276cc42 and previous BOM. 57 mA standalone baseline, 5.04 V, stable and serial functional reported. ST UM1724 Rev17 §§7.5.1/7.5.4 gives 300 mA total USB ceiling with JP1 open after enumeration; U4 500 mA maximum is additionally subject to upstream and thermal limits. Analog Devices MAX31865 Rev3 pp.2–4, 17: VDD/DVDD 3.0–3.6 V, shutdown 3 mA max, active unloaded 3.5 mA max with no communication, conditional extra 0.4 mA, CS high disables serial input activity. Digital pins limited to DVDD + 0.3 V. With J15/J16/J14/J17 MCU signal harnesses, J18 sensor, J12_1/J12_2 drivers, J2–J11 field devices, J_24V_INPUT1 and J_5V_INPUT1 disconnected, no GPIO-powered load or external source path exists in the reviewed net topology. +5V_CONTROL only routes to positive driver terminals and supply connectors. Eight 10k pull-ups add 2.64 mA nominal if all pulled low; normally open with no field power and no J15 harness. U11 supply increment estimated <= 3.9 mA under unloaded noncommunicating datasheet conditions, 6.54 mA with nominal pull-up allowance. Preliminary conservative planning allowance 20 mA carrier increment (engineering allowance, not a measured bound), total 77 mA against 300 mA. At 5.04 V input the incremental 3.3 V linear-regulator dissipation for 20 mA is approximately 0.035 W, not a full thermal qualification. Existing PCB C_VDD1/C_DVDD1 100 nF each; startup waveform and protection response unmeasured. No independent rail feed, no hot plugging, no GPIO connected during this first test; J13 only. MAX31865 CS/SDI/SCLK are not externally biased on reviewed PCB, so define states before power via temporary insulated 10k resistors (10–47k acceptable): J17:3 CS to J13:1 +3V3; J17:4 SCLK and J17:5 MOSI/SDI each to J13:3 GND_LOGIC. Leave J17:1/:2 outputs open, no MCU signal harness. Resistors remove with all power off before SPI integration. Do not directly connect signals to 5 V. Check physical assembly, correct pin positions and secure insulating support; verify resistor values and connections unpowered; recheck no sustained near-short at J13 rail pairs after fitting. If unavailable, keep disconnected and review alternative defined-input configuration. References: https://www.st.com/resource/en/user_manual/um1724-.pdf ; https://www.analog.com/media/en/technical-documentation/data-sheets/MAX31865.pdf . ST PDF screenshots unavailable; text confirmed, MAX31865 pp.2–4 screenshot verified.

Disposition: preliminary design review supports a conditional, supervised non-motion logic-rail-only test after above setup checks; not a full integrated USB budget, fault protection or safety validation. No TB6600, motor, heater, field PSU or GPIO harness. 100 mA observed total USB current proposed conservative diagnostic stop threshold (not an automatic current limiter, not manufacturer's max); use known protected host USB and immediately disconnect on abnormal current/voltage, failed enumeration, unexpected heat/smell. No powered test yet performed. General carrier/motor integration hold unchanged.

**BC-C02-L1 — first isolated logic rail power-up (planned, conditional on PB.2 setup checks):** With USB unplugged, fit verified W22 CN6:4 -> J13:1, W23 CN6:5 -> J13:2, W24 CN6:6 -> J13:3 and temporary U11 input resistors as above; all other connections absent. Set UNI-T to DC volts, COM and V/ohm jacks. Arrange safe insulated test access before energizing; use KJ-KayJI inline USB tester with confirmed serial pass-through. Reconnect USB, check LD3, USB enumeration, total current. Stop immediately if sustained displayed current exceeds 100 mA, voltage abnormal, reset or heating; disconnect USB before moving any probes or wiring. Record USB current and voltage, observed max over 30 s, J13:1 to :3 (3.3 V nominal; proposed diagnostic 3.15–3.45 V), J13:2 to :3 (5 V nominal; proposed diagnostic 4.75–5.25 V); if outside diagnostic band stop/review, not an absolute device limit. Check CS high and SDI/SCLK low if safe insulated access. No motion commands; no signal or field connection. Power off after measurements. If any setup check cannot be verified, keep unpowered. Pass requires actual results and review; no authorization beyond this narrow test. Future staged GPIO/field/driver load budgets and stop qualification still required.

### Streamlined execution — BC-C02-L1 (2026-12-31)

Owner requested faster commissioning through grouped tests, retaining ADR-009 USB single-source topology. This execution format supersedes the earlier step-by-step reporting cadence, not the technical prerequisites or safety holds. Keep all existing IDs and historical evidence. One operator report and one commit per completed group, including numerical readings and exceptions; stop and report failures immediately. No repetition of previously passed C01/C02A/C02B/PB.1 unless wiring/configuration changed or a new anomaly warrants it.

**Group L1 — isolated PCB logic power (execute now, conditional PB.2 disposition):** Unplug USB; disconnect every carrier connection except planned J13 harness and temporary passive bias leads. J_5V_INPUT1, J_24V_INPUT1, J14–J18 signal/sensor harnesses, J12_1/J12_2, field devices, motor and heater absent. With carrier isolated fit three verified 10–47 kΩ resistors: J17:3 CS to J13:1 (+3V3), J17:4 SCK to J13:3 (GND_LOGIC), J17:5 MOSI to J13:3; J17:1/:2 open. Verify connections and recheck all three J13 rail pairs for no sustained near-zero resistance (not necessarily OL with bias resistors installed). Connect W22 CN6:4 to J13:1, W23 CN6:5 to J13:2, W24 CN6:6 to J13:3 with power off. JP1 open, JP5 USB, JP6 fitted; no other power source. Secure board and insulated measurement access. Use KJ-KayJI USB tester and UNI-T in DC voltage mode with COM/VΩ leads. Power through USB; LD3 and enumeration normal. Stop immediately for abnormal voltage, reset, heating, smell, short or displayed total current >=100 mA (conservative diagnostic threshold, not hardware current limiting). Disconnect USB before moving wiring/probes; do not hot-plug. Record in one report: L1.1 USB voltage and current idle/observed max; L1.2 J13:1–3 3.15–3.45 V; L1.3 J13:2–3 4.75–5.25 V; L1.4 stable over 30 s; L1.5 serial communication functional; L1.6 no abnormal heating. Include LD3 state and preparation PASS/FAIL. Check CS high and SCK/MOSI low if safe insulated access. End with USB disconnected. Diagnostic bands only; no transient qualification. No powered test if preparation incomplete.

**Subsequent grouped roadmap (not authorized by L1 pass alone):** L2 logic signal integration and MAX31865 SPI (remove temporary bias with power off; verify MCU pin allocation, reset/idle states, GPIO budgets and sequencing first); C03 separate 24 V field rails with all field loads/driver absent; C04/C05 MCU initialization and motion electrical outputs with motor disconnected and interface compatibility reviewed; C06/C07/C08 E-stop monitoring, proximity and real PT100 input functions (separate reviewed wiring, E-stop monitoring contact unresolved); BC-ABC01 integrated protected unloaded/uncoupled motor commissioning only after A/B identity, DC switching/protection, stop/reset/restart and task-risk gates. Heater/mains and coupled mechanisms excluded. Detailed criteria remain in VTP; group scope and prerequisites reviewed before each group. No outcomes added to VTL/VVR until actual reports.

### L2 simplified input-state preparation — 2026-12-31

Operator clarifies the three temporary L1 resistors were not connected; L1 rail observations retained with configuration deviation. Duration 30 s confirmed. For the limited, supervised, common-supply SPI register test only, prioritize CS reset pull-up: fit one 10 kΩ (10–47 kΩ acceptable) from J17:3 CS to J13:1 +3V3 using secure insulated leads or breadboard in parallel with PA4; no PCB soldering required. The MAX31865 disables SCLK/SDI inputs with CS HIGH (ADI datasheet Rev3 p.17 Table 8; https://www.analog.com/media/en/technical-documentation/data-sheets/MAX31865.pdf). STM32F446 GPIO reset state can be high impedance (RM0390 GPIO functional description). Hence SCK/MOSI pull-downs optional in this restricted test provided CS is biased high at reset, common supply maintained, and STM32 drives mode-1 SCK/MOSI after initialization. A firmware-high CS alone does not establish hardware reset state. No direct strap of CS to 3.3 V. No separate supply or hot-plug. Keep field, motor and heater isolated; no real thermal mode. Latest reviewed main.c at 82be33d already initializes PA4 SET; .ioc does not explicitly set PA4.PinState, so verify after any CubeMX regeneration. Build/flash reviewed firmware standalone, verify CS idle high and SCK low. Verify pin mapping in existing NUCLEO header reference, connect J17 only with USB removed, leave DRDY open, retain J13 power. Check current/rails and idle states in same L2 group; stop at >=100 mA displayed or abnormal behavior. RTD?, RTDTEST twice, final RTD? (0x00, reversible 0x10 test, restore 0x00). No repeated full L1 group or claim of startup transient validation. Future PCB revision should review permanent CS bias; other pulls by design review.

### L2 failure isolation (2026-12-31)

**BC-C02-L2 result (2026-12-31):** Group FAIL: 60.8 mA steady/observed max and no abnormal heating, CS 3.29 V, SCK 1.27 V, all RTD? and RTDTEST commands no response. Build/flash and preparation blank. CS pull-up 47k previously proposed by operator, installation unconfirmed. L1 rail evidence unchanged. SCK reading not consistent with intended static idle low but DMM cannot resolve toggling or high impedance. Current source review at 138e2b7: SPI1 mode 1, AF5 PA5/6/7, PA4 initialized SET, USART2 115200, STEP commissioning enabled, motor/isolated diagnostic flags off, SIMULATION_MODE=1; HMI processes CR or LF-terminated commands. Actual flashed binary unknown. SPI HAL may leave peripheral disabled before first transaction; do not conclude short, clock activity or MAX31865 defect. Disconnect USB and remove carrier harnesses; next standalone UART regression using same tester, normal startup banner, '?' and 'M0' separately with CR termination, 115200 8N1/no flow control, correct ST-LINK virtual COM port. Record actual outputs and standalone PA5-to-GND idle voltage if safe access; if standalone fails, diagnose firmware/serial first; if passes, review unpowered J17 harness mapping and shorts before reconnecting. No firmware changes in this update. No field/motor or heater authorization.

Do not repeat RTDTEST until basic serial response established. Use only one command terminator (CR or LF) and wait for response. If no startup banner, inspect COM selection, tester data path, reset, flashed image and debugger state; if banner but no commands, investigate UART RX/IRQ and HMI task before SPI. PA5 static DMM voltage alone is not proof of actual clock signal. No reconfiguration of clocks or GPIO until isolation evidence collected.

### BC-C02-L2-D2 — connected SPI physical-path checks

**L2-D1 configuration clarification (2026-12-31):** Operator confirms PCB connected but not powered by Korad during reset recovery. Expected U11 logic supply through J13 3.3 V; no separate field or 5 V source required. Previous RTDTEST failure therefore remains a valid failed connected-interface observation subject to verifying actual U11 supply and harness. No new measurement. Next L2-D2: with USB unplugged, isolate J17 harness at both ends and verify end-to-end PA4→J17:3, PA5→:4, PA6→:2, PA7→:5, GND→:6; verify no continuity between isolated signal wires and inspect orientation. Verify actual CS pull-up 47k from J17:3 to J13:1 with power off, secure leads, check J13 and U11 VDD/DVDD rail continuity (prefer accessible C_VDD1/C_DVDD1 supply pads, not direct fine-pitch probing) and GND return. After satisfactory checks reassemble reviewed L2 configuration with J13 and J17 only, all other sources and devices absent. Measure voltage across accessible U11 decoupling capacitor pads only if insulated access is safe, or use verified rail test point, nominal 3.3 V; observe current below 100 mA and no heat/reset. Recheck CS idle, issue RTD? then RTDTEST once; stop on failure. If mapping and supply correct but test still fails, review STM32 SPI registers/clock waveforms using debugger or logic analyzer and component assembly before firmware changes. No further power if wiring uncertain. Korad, field/motor/heater remain disconnected. No new firmware changes.
