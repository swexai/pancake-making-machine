# Bench commissioning — plan and status

**Rev:** 0.49 | **Status:** Active working plan; operator-reported results tracked in formal verification records.

Use [reference schematics](reference_schematics.md) and [verification plan/log/report](../verification/rev0.1/README.md). Formal evidence is authoritative; this page is navigation, not a second result log. Follow the [development roadmap](roadmap.md) and P1 procurement gate; permanent cabinet procurement is deferred until basic system verification passes.

| Phase | Current disposition |
|---|---|
| PCB rail bring-up, MCU communication | Partial verification recorded |
| STEP/DIR/ENA electrical diagnostics | Partial; loaded interface and PWM configuration unresolved |
| MAX31865 SPI | Register test recorded; real PT100 pending |
| Existing fuse/switch and NC wiring | Unpowered checks recorded; fault/inrush and powered transfer not qualified |
| A/B external power and independent stop | K1 LC1D12BL purchased; S3 ZB5AA3 + ZB5AZ101 owned; integrated D1; protection and stopping qualification open |
| K1 static contact prechecks BC-P02/P03 | Five operator-reported results PASS; see verification records; review pending |
| S3 reset precheck BC-P04 | Operator reports PASS; individual readings not supplied; review pending |
| S2 NC/latch precheck BC-P05 | BC-P05-R1 operator-reported PASS; 11–12 NC, 23–24 NO; DC rating/positive opening pending |
| K1 coil activation BC-P06 | PASS for basic coil activation/release; three cycles at 24 V, CV, mean 0.110 A; review pending |
| K1 dry-contact transfer BC-P06B | PASS (preliminary only) after operator correction: loose probing on 3L2–4T2; initial observation retained; loaded switching unqualified |
| Circuit B assembly BC-P07 | PARTIAL; wired and BC-P07A unpowered paths reported PASS; F2 5 A / 32 V DC and control wire 1 mm (assumed 1 mm²) reported; protection/configuration review pending |
| Relay tests BC-B01…B11 | BC-B01…B09 operator-reported PASS for preliminary coil-only checks; BC-B10 operator explicitly confirms K1 ON on E-stop release with RESET held; monitored-reset objective FAIL; implementation deferred under DEV-001; BC-B11 aggregate diagnostic report recorded; exact state unconfirmed, restart limitation open; protection/rating review remains open |
| Circuit A unpowered check BC-A01 | BC-A01.1…A01.7 operator-reported PASS for unpowered continuity; configuration review pending |
| Circuit B terminal identity | OPEN: latest S3 11–12 / 23–24 report conflicts with prior S3 3–4 / S2 11–12 / 23–24; resolve before energizing |
| Circuit A harmless-load check BC-A02 | BC-A02.1…A02.8 operator-reported PASS; BC-B11 diagnostic recorded; actual F1 3 A / F2 10 A 32 V DC; protection/identity review open |
| C interfaces and monitoring | BC-C01.1–.8 operator-reported PASS; BC-C02A rail checks aggregate PASS; JP1 open confirmed; JP5 USB mode reported; BC-C02B.1–.8 preliminary PASS reported; USB current budget, sequencing/backfeed and protection review NEXT; monitoring pending |
| Powered motion / speed / acceleration | BLOCKED |
| Sensors, integration and heater | Pending; separate safety gates |

Before powered motion: qualify actual DC switch/relay/fuse coordination, stop behavior, stuck reset/welded contact hazards and restart prevention; verify monitoring and ENA polarity, guard movement, and satisfy verification plan. Do not bypass FAULT_ESTOP. Use isolated continuity measurement only on de-energized circuits. Follow the formal test plan for method and record actual results with configuration and instruments.

Next: complete BC-P01 and document actual fuse part/breaking rating and holder, wire cross-section/termination and mounting details, and contact DC operational ratings (S2 DC-13 5 A operator-reported; applicability at 24 V and source verification open); apply [DEV-001 in ADR-007](adr/ADR-007.md): keep RST-01 OPEN but defer production redesign; BC-A01 unpowered continuity reported PASS; BC-A02 aggregate PASS reported; BC-C01 aggregate PASS reported; next verify standalone NUCLEO supply (BC-C02A), then review logic harness and current budget, resolve S3 terminal identity and review actual F1/F2 protection. BC-B11 diagnostic remains limited. Complete Circuit C and firmware checks separately. A guarded uncoupled bare-motor test requires its own competent pre-power risk review; no motor authorization from the deferral. Firmware regression can proceed with motion power disconnected. Powered motion remains blocked until its own prerequisites are satisfied. Procure and assemble the permanent cabinet only after P1 passes; safety-critical mounting, protection and guarding must not be deferred.

**PSU1 wiring allocation (2026-12-29):** Owner agrees A uses 5 (+V)/3 (-V), B uses 6 (+V)/4 (-V); see [reference V0.16](reference_schematics.md). Separate terminal pairs on one common output. Verify markings before connection; no new test result or power-on authorization. S3 identity hold and BC-A02 prerequisites remain open.

**BC-A02 configuration report (2026-12-30):** Operator reports sharing one 24 V Korad output between A and B. This agrees with the proposed temporary arrangement in reference V0.17. Energization state, 0.200 A current limit, physical disconnection of other supplies, distribution/termination, dummy-load suitability and other pre-power prerequisites have not been independently confirmed. Terminal identity discrepancy remains open. No new test result or power-on authorization.

**BC-A02 readiness report (2026-12-30):** Operator reports ready after discussion of 47 kΩ load. Use 47 kΩ, at least 0.25 W and suitable voltage rating, as the candidate for preliminary voltage-state verification only. Actual resistor rating, all terminal identity checks and other pre-power prerequisites remain to be verified; readiness is not a test result or a safety approval.

**Actual fuse update (2026-12-30):** F1 3 A (DC voltage rating not separately stated); F2 10 A / 32 V DC. Supersedes earlier reported values. Exact parts/holders and protection coordination open. Do not energize further until review; disconnect Korad after test. See reference V0.19 and verification report.

**Physical board identification (2026-12-30):** Operator reports no J2/J6 on physical PCB. Repository layout includes both; reference V0.21 records positions and pad nets. C01.1/.2 pending identification; C01.3–.8 may proceed unpowered on positively identified pins. No test result or hardware change claimed.

**J2/J6 identification update (2026-12-30):** Operator confirms both connectors are present. Prior absence report resolved. All eight original BC-C01 unpowered checks may proceed on positively identified pins, with the board isolated. No test result claimed; power-on remains blocked.

**BC-C01 result (2026-12-30):** All eight unpowered checks reported PASS in aggregate. Individual readings and setup not separately recorded. Next BC-C02A on NUCLEO alone, carrier and all other circuits disconnected; no motor/field power. C02B carrier hookup not authorized until its review. See reference V0.23 and VTP.

**Power selection accepted (2026-12-30):** [ADR-009](adr/ADR-009.md) records normal USB-powered NUCLEO -> J13 supply, alternate J_5V_INPUT1 disconnected. BC-C02A remains next, with NUCLEO alone. C02B current budget, harness and backfeed review remain open; no new test result.

**C02A result (2026-12-30):** Operator reports standalone test PASS as expected and CN6 in use. Actual rail readings and JP1/JP5 settings not separately reported. CN6 mapping verified against ST UM1724 and recorded in reference V0.25. Next C02B unpowered checks and current-budget review; do not energize carrier yet. No PCB/firmware changes.

**JP1 update (2026-12-30):** Operator confirms open. USB total 300 mA ceiling following successful enumeration. C02B remains unpowered; baseline standalone USB current may be measured using a data-pass-through USB power meter. No carrier energization until harness, resistance and budget review. See VTP.

**Current diagnostic (2026-12-30):** JP5 USB selection confirmed; both logic branch current readings reported 00.0 µA. Inconclusive, not a PASS. Next validate DMM on separate known resistor with current-limited source and confirm actual jack/range; complete BC-C02B harness/resistance checks before further carrier power. Total USB consumption remains unknown.

**Meter diagnostic update (2026-12-30):** Operator clarifies carrier was unpowered during earlier zero-current observations; independent 47 kΩ current test subsequently reports .000 (FAIL). Verify known voltage, isolated resistor value, series wiring, correct INPUT/COM and 2 mA DC range, HOLD off; current fuse suspected but not proven. Manufacturer IMT23002 manual specifies INPUT fuse 250 mA/600 V fast, 10 A input separate 10 A/600 V fast. If abnormal operation persists, remove instrument from service pending qualified fuse/instrument check; do not bypass or substitute fuses. C02B pre-power checks and current budget remain pending. No PCB defect inferred.

**Meter diagnostic update (2026-12-31):** Both internal fuses reportedly beep in continuity mode. Fuse failure less likely if individually isolated; actual current path remains unverified. Next compare Korad current directly with a known resistive load versus DMM inserted in series (candidate previously used 100 Ω, at 1 V, 20 mA limit; verify resistor first). Record supply voltage/current/mode and DMM display. Meter fully reassembled before powered test; no PCB or other circuits attached. BC-C02B and power budget gate unchanged.

**Known-load comparison (2026-12-31):** Direct Korad load current reported 0.009 A; DMM inserted reads .000 mA on 2m setting, wrong range for expected 9 mA. Series Korad reading not supplied. Repeat with 20 mA DC range, INPUT/COM, output off during changes; record both displays. C02B and PCB power hold unchanged.

**Meter comparison repeat (2026-12-31):** DMM reports 0.00 mA after requested 20 mA range change. Actual range not separately confirmed, Korad current with meter in series still needed to distinguish open path from measurement/display fault. No PCB connected; C02B pre-power gate unchanged.

**Meter series-current update (2026-12-31):** Korad reading corrected to 0.000 A with DMM in series (DMM 0.00 mA), versus direct-load 0.009 A. If output is enabled at 1 V in CV mode, suspect open/high-resistance series path. Confirm output state, lead seating, INPUT/COM and DC range. Optional separate path comparison using 10 A jack and matching DC 10 A range, with Korad output disabled before changes and unchanged 1 V/20 mA limit and 100 ohm load; observe Korad current, since DMM 10 A resolution may be insufficient. If fault persists remove instrument from service pending qualified assessment. C02B pre-power gate unchanged.

**Alternate current-path result (2026-12-31):** Korad 0.009 A reported on requested 10 A jack/range test, matching direct-load baseline. PASS for current conduction only; low-current INPUT path remains suspect, not an established fuse or internal component failure. DMM current accuracy not established. Remove suspect meter from service pending qualified assessment; use a known-good meter for remaining C02B checks and a data-pass-through USB power meter for total NUCLEO current. C02B pre-power and budget review remain open; no PCB energization authorization.

**Instrument recovery decision (2026-12-31):** Operator intends to replace the suspect DMM current-input fuse and purchase a reliable multimeter. Fuse failure is not established (continuity previously reported); replacement must be the exact manufacturer-approved type including voltage, speed, dimensions and breaking capacity, with instrument disconnected and serviced per manufacturer instructions. No repair or purchase confirmed. Retest the isolated known-load circuit before returning the instrument to service; use a verified instrument for BC-C02B. Carrier energization and USB budget review remain pending.

**Replacement meter result (2026-12-31):** Operator repeats independent Test 2 with UNI-T and reports 8.98 mA, consistent with earlier 0.009 A Korad baseline. BC-C02-I-METER-05 preliminary functional PASS for this current point only. Exact model (UT131D presumed), range and concurrent supply readings not separately confirmed. Resume BC-C02B unpowered harness/resistance checks using UNI-T after basic voltage/resistance/continuity cross-checks. Schneider remains out of service pending repair/verification; no need to delay unpowered PCB work solely for fuse replacement. Carrier power budget and all power-on gates remain open.

**BC-C02B partial result (2026-12-31):** Operator reports .1–.3 PASS and .5–.7 OL. Record six preliminary passes (continuity or no-low-resistance screening only); OL is out of selected range, not proof of infinite resistance, isolation withstand or valid rail routing. Unpowered isolated setup and UNI-T use assumed from preceding instructions; exact range, probe polarity, settling and basic meter cross-checks not separately reported. Next .4 all three disconnected wire pairs (W22–W23, W22–W24, W23–W24) must show no continuity; .8 confirm J_5V_INPUT1 disconnected and actual CN6 ground pin (6 or 7), with JP1 open and JP5 USB selection already reported, reconfirm if changed. USB current budget, sequencing/backfeed and protection review still required before carrier energization. Keep all power disconnected for remaining unpowered tests.

**BC-C02B.4 result (2026-12-31):** Operator reports PASS after instruction to check all three disconnected wire pairs W22–W23, W22–W24, W23–W24. Record aggregate preliminary PASS; individual readings and actual isolated setup not independently confirmed. Seven of eight C02B checks now reported PASS. C02B.8 remains open: confirm J_5V_INPUT1 disconnected and actual CN6 ground pin (6 or 7); JP1 open and JP5 USB selection previously reported. USB budget, sequencing/backfeed and protection review remain required before carrier energization. No change to other holds.

**BC-C02B.8 result (2026-12-31):** Operator reports CN6 pin 6 and J_5V_INPUT1 disconnected, labeling the message C02B.4. Interpreted as C02B.8 configuration closure, not a repeat isolation test. JP1 open and JP5 USB mode previously confirmed, assumed unchanged. W24 allocation CN6:6 -> J13:3 confirmed by operator. All eight C02B checks now recorded as preliminary PASS, with independent review pending. Next establish standalone NUCLEO USB baseline and carrier 3.3/5 V current budget, including regulator/upstream limits, transient margin, sequencing/backfeed and protection review. Keep carrier disconnected from NUCLEO and all sources until review; no new powered carrier or motor authorization.
