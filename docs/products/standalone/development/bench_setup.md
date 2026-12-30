# Bench setup — modular commissioning cabinet

**Document:** SWEXAI-BC-SETUP-001 | **Rev:** 0.5 | **Status:** Proposed | **Scope:** Standalone V1 development

Target enclosure 500 W × 400 H × 200 D mm (40 L), removable mounting plate, 35 mm DIN rails, slotted ducts, accessible operator controls and spare space ~25–30%. Actual clearance and cooling must be checked before purchase/drilling. Prefer keeping mains PSU in separate properly guarded supply enclosure; Korad and PC external. Main cabinet low voltage only.

**Procurement gate (2026-12-28):** Keep this Rev 0.3 cabinet design as a planning baseline. Defer permanent cabinet, rails, ducts, X1–X8 terminals, glands and harnesses until [roadmap gate P1](roadmap.md#4-gate-p1--basic-system-verification-passed) passes. Obtain any components and secure mounting/guarding needed for safe temporary verification before testing. Cabinet envelope and safety gates unchanged; drawing Rev 0.3 identifies acquired K1 and integrated D1.

## Cabinet general arrangement

![SWEXAI bench cabinet — internal layout, operator door and depth](assets/bench_cabinet_layout.svg)

[Open the full-size engineering drawing (SVG)](assets/bench_cabinet_layout.svg) — **SWEXAI-BC-GA-001, Rev 0.3**, concept only.

### Mechanical layout and mounting

| Area | Proposed arrangement | Mounting / verification |
|---|---|---|
| A — Motor power (left) | F1, K1, TB6600 | Secure existing inline F1 or use suitable rail adapter; LC1D12BL direct rail mounting, no socket; driver fixed to plate per manufacturer cooling instructions |
| B — Relay control (upper right) | F2, control connections; D1 integrated in K1 | 35 mm rail and separate control wiring; K1 coil/AUX are part of the one relay in A |
| C — Logic (lower right) | NUCLEO and SWEXAI-CTRL | Insulated standoffs/carriers, USB access and strain relief |
| Bottom | X1/X3 motor domain on left; X2/X4–X7 field/signals and internal X8 on right | DIN terminal rail, segregated entry, labels and spare terminals; X8 has no cable gland |
| Door | S1 motor ON/OFF, S2 latching E-stop, S3 momentary RESET | Locate for unobstructed access; verify actual cutouts, contact-block rear clearance and flexible door harness |

The 500 × 400 × 200 mm dimension is the **nominal external cabinet envelope**. Internal backplate outline and component rectangles in the drawing are illustrative allowances, not measured footprints. Reserve ~25–30% spare space as a target; actual fit, heat dissipation and component clearances are not yet established. Qualify K1/F2/D1 for safe temporary verification first. After P1, confirm enclosure selection, obtain mounting drawings and measure the PCB/NUCLEO/TB6600, then prepare a dimensioned drill/rail schedule if needed. No drilling or purchase approval is implied.

### External equipment and wiring separation

Keep the Mean Well in a properly guarded supply enclosure and the Korad and PC outside the cabinet. No 230 V wiring or heater in this cabinet. Bring motor supply and motor phase wiring through the power-side entries; bring field and sensor signals through separate entries. Do not join the independent supply returns or isolated PCB domains without a verified design. Inspect bonding where required, door harness slack and cable gland sizes. The physical arrangement does not change the [A/B electrical topology](reference_schematics.md).

## Internal wiring and design for troubleshooting — Rev 0.3

**Agreed layout direction, implementation pending.** Use direct labeled internal wiring for power and relay connections, ordinary feed-through terminals X1–X7 for external equipment, and six independent knife-disconnect terminals X8 for the internal PCB-to-driver interface. No switch per signal, no additional power switches or indicators initially. Use Korad output ON/OFF for routine field-power control and USB disconnection for MCU logic; neither is a substitute for verified isolation of all energy sources. Retain S1, S2, S3 and the existing protection/stopping concept. Keep the PC console as the diagnostic interface. Door display deferred; reserve uncut space.

### Internal power and signal paths

```text
PSU1:5 (+24 V) -> X1:A+ -> F1 -> S1 -> K1 main NO -> TB6600 V+
PSU1:3 (0 V)   -> X1:A- ----------------------------> TB6600 V-
PSU1:6 (+24 V) -> X1:B+ -> F2 -> Circuit B relay control
PSU1:4 (0 V)   -> X1:B- ----------------------------> K1:A2

Korad field supply -> X2 -> SWEXAI-CTRL field supply
PC / USB -> STM32 NUCLEO -> MCU interface on SWEXAI-CTRL
SWEXAI-CTRL J12_1 -> X8 (six disconnects) -> TB6600 signal inputs
TB6600 A+/A-/B+/B- -> X3 -> external NEMA23 motor
PCB field interfaces -> X4 proximity / X5 PT100 (pending qualification)
```

This is a routing overview, not installation wiring. Preserve independent supply returns and the existing A/B topology. Circuit C pin allocation traced from active schematic in reference V0.20; physical orientation, input current, polarity and signal behavior remain to be verified.

### X8 — internal signal disconnect/test interface

![X8 six-channel diagnostic wiring](assets/x8_signal_disconnect.svg)

| X8 terminal | PCB signal (J12_1, schematic-derived pin order) | TB6600 signal |
|---|---|---|
| X8:1 | J12_1:1 PUL+ | PUL+ |
| X8:2 | J12_1:2 PUL− | PUL− |
| X8:3 | J12_1:3 DIR+ | DIR+ |
| X8:4 | J12_1:4 DIR− | DIR− |
| X8:5 | J12_1:5 ENA+ | ENA+ |
| X8:6 | J12_1:6 ENA− | ENA− |

All six knives normally closed. Each is a separate series connection; **no bridging comb** across terminals, even where positive signals share a rail on the PCB. Mount together on TS35 on the signal side of the terminal rail, near the PCB/driver routing boundary; use a dedicated short rail if actual layout requires. X8 is internal only; it has no external cable gland. Use labeled flexible stranded conductors, proposed 0.25–0.5 mm², with terminations accepted by both connector manufacturers. Route as three paired signal circuits where practical, separated from motor phase and power wiring.

**Candidate:** six Phoenix Contact PT 2,5-MT, item 3210156 (push-in knife-disconnect, 35 mm rail). [Manufacturer specifications and accessories](https://www.phoenixcontact.com/en-us/products/disconnect-terminal-block-pt-25-mt-3210156). Swedish term: knivfrånskiljarplint. Allow space for six units, end cover, end stops, markers, lever movement and probe access. Confirm exact conductor/ferrule sizes, low-current contact reliability and compatible touch-protected test adapters before selection. No product qualification or purchase implied.

### Diagnostic method and limitations

- Isolate motor supply and all sources that can energize the circuit before moving knives or changing meter connections; verify absence of voltage and discharge stored driver energy. Do not rely on S1, RESET or opening ENA as safety isolation.
- Open the appropriate X8 signal pair for an unloaded investigation; with motor power isolated, controlled logic-only tests may be performed in accordance with the verification plan. ULN2803 open-collector outputs may need a specified test load to make readings meaningful.
- Compare loaded and unloaded measurements only under the approved test configuration. Use appropriate test adapters and the correct reference for each isolated domain. A DC multimeter cannot establish PWM waveform/frequency/duty cycle. Never use resistance/continuity mode on a live circuit.
- Close all six knives with sources isolated, inspect labels and continuity, and record configuration before resuming commissioning. X8 is **not a safety disconnect**. Opening signals can leave driver inputs in unintended states; driver ENA semantics remain unqualified.
- Prefer accessible existing terminals and appropriate test adapters over adding permanent measurement wiring or separate LED modules. Candidate measurement locations: X1 motor supply, after F1 and K1, coil A1/A2, X2 PCB field supply, existing PCB rail points (+24 V, 5 V, 3.3 V with their verified reference domains), and X8 signal pairs. Do not bridge grounds or add long probe leads to sensitive signals.

### Procurement delta for Rev 0.3

| Item | Quantity | Disposition |
|---|---:|---|
| X8 knife-disconnect terminals | 6 | Candidate 3210156 |
| Compatible end cover, end stops, markers | As needed | Select with terminal family |
| Compatible insulated test adapters | 2 proposed | Confirm accessory and meter compatibility |
| Added power switches, LED indicators, display | 0 | Deferred / unnecessary initially |

See [ADR-006](adr/ADR-006.md) for the modular cabinet decision and [reference schematics](reference_schematics.md) for the controlled A/B circuits. Motor and heater power remain OFF until existing safety gates are satisfied.

## Functional layout (text reference)

```text
+------------------------------------------------+
| A: MOTOR POWER      | B: RELAY CONTROL          |
| F1, K1 (one relay)  | F2, D1 inside K1           |
| TB6600 on plate     |                           |
|                     | C: NUCLEO + CTRL PCB      |
| Separate wiring ducts; power vs signal          |
| DIN rail: X1/X3 | X8 | X2/X4–X7                 |
| Bottom cable glands / strain relief             |
+------------------------------------------------+
Door: S1 MOTOR ON/OFF | S2 E-STOP | S3 RESET
External: Mean Well (guarded), Korad, PC, NEMA23
```

K1 LC1D12BL physically mounted once; coil and AUX are Circuit B. D1 integrated in K1; no separate suppressor/socket. S3 is ZB5AA3 + ZB5AZ101. See reference schematics and inventory for acquired hardware and qualification status. S1 does not substitute for independent stopping. TB6600 screwed to plate with ventilation, PCB/NUCLEO on standoffs or carrier; verify manufacturer clearances and temperature.

| Terminal | Allocation (proposed) |
|---|---|
| X1 | Mean Well A+/A- and B+/B- (four feed-throughs proposed) |
| X2 | Korad field +24 V / GND_FIELD |
| X3 | A+, A−, B+, B− motor |
| X4 | Proximity supply/return/signal |
| X5 | PT100 three-wire |
| X6/X7 | Reserved |
| X8 | Six internal PCB-to-driver signal disconnects |

Use labeled W01–W16 (W17/W18 retired) from [schematics](reference_schematics.md). Keep separate power domains; separate power and signal ducts. Proposed motor 1.5 mm² and control 0.75 mm²; qualify ampacity, termination and fuse coordination. Wire color conventions internal only; reserve green/yellow for PE. Verify grounding/bonding and guard mains.

Equipment and procurement: see [inventory](electrical_components_and_purpose.md). Proposed accessories: enclosure, 2–3 rails, duct, terminal blocks/end stops, six X8 disconnects, cable glands, ferrules/crimper, wire labels, standoffs. Existing inline F1 may use secured mounting; do not assume DIN conversion required.

Permanent cabinet assembly order (after P1): layout dry fit → rails/duct → controls → A/B unpowered wiring → inspection/continuity → relay tests with driver disconnected → C → reverify safety gate before motion. No mains/heater work authorized.

**PSU1 routing refinement (2026-12-29):** Owner-approved physical supply allocation in [reference V0.16](reference_schematics.md): A from 5/3, B from 6/4. For the future cabinet, propose four X1 feed-through terminals instead of two to preserve the separate branch conductors from PSU1. These remain common electrical potentials at PSU1, not isolated outputs. No jumper needed at X1; confirm terminal quantities and fit before procurement. Cabinet procurement deferred; no change to physical cabinet or motor authorization.

**Circuit C pin allocation (2026-12-30):** See [reference V0.20](reference_schematics.md#c--embedded-control-and-monitoring). Confirm board pin orientation before wiring. X8 remains deferred. General arrangement unchanged; no PCB or harness modifications authorized.
