# Bench commissioning — plan and status

**Rev:** 0.20 | **Status:** Active working plan; operator-reported results tracked in formal verification records.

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
| Relay tests BC-B01…B11 | BC-B01…B09 operator-reported PASS for preliminary coil-only checks; BC-B10 diagnostic reported matching predicted limitation (interpretation pending explicit K1 state); monitored-reset objective FAIL; BC-B11 deferred to separate Circuit A evaluation; protection/rating review remains open |
| C interfaces and monitoring | Pending completion |
| Powered motion / speed / acceleration | BLOCKED |
| Sensors, integration and heater | Pending; separate safety gates |

Before powered motion: qualify actual DC switch/relay/fuse coordination, stop behavior, stuck reset/welded contact hazards and restart prevention; verify monitoring and ENA polarity, guard movement, and satisfy verification plan. Do not bypass FAULT_ESTOP. Use isolated continuity measurement only on de-energized circuits. Follow the formal test plan for method and record actual results with configuration and instruments.

Next: complete BC-P01 and document actual fuse part/breaking rating and holder, wire cross-section/termination and mounting details, and contact DC operational ratings (S2 DC-13 5 A operator-reported; applicability at 24 V and source verification open); confirm explicit BC-B10 K1 state at E-stop release while RESET held; review restart prevention and hardware safety architecture before further powered integration. Defer BC-B11 until reviewed harmless-load Circuit A evaluation or design analysis. Complete A/C checks separately. Firmware regression can proceed with motion power disconnected. Powered motion remains blocked until its own prerequisites are satisfied. Procure and assemble the permanent cabinet only after P1 passes; safety-critical mounting, protection and guarding must not be deferred.
