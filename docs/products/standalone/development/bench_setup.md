# Bench setup — modular commissioning cabinet

**Document:** SWEXAI-BC-SETUP-001 | **Rev:** 0.2 | **Status:** Proposed | **Scope:** Standalone V1 development

Target enclosure 500 W × 400 H × 200 D mm (40 L), removable mounting plate, 35 mm DIN rails, slotted ducts, accessible operator controls and spare space ~25–30%. Actual clearance and cooling must be checked before purchase/drilling. Prefer keeping mains PSU in separate properly guarded supply enclosure; Korad and PC external. Main cabinet low voltage only.

## Cabinet general arrangement

![SWEXAI bench cabinet — internal layout, operator door and depth](assets/bench_cabinet_layout.svg)

[Open the full-size engineering drawing (SVG)](assets/bench_cabinet_layout.svg) — **SWEXAI-BC-GA-001, Rev 0.1**, concept only.

### Mechanical layout and mounting

| Area | Proposed arrangement | Mounting / verification |
|---|---|---|
| A — Motor power (left) | F1, K1, TB6600 | Secure existing inline F1 or use suitable rail adapter; relay socket/rail TBD; driver fixed to plate per manufacturer cooling instructions |
| B — Relay control (upper right) | F2, control connections; D1 at K1 | 35 mm rail and separate control wiring; K1 coil/AUX are part of the one relay in A |
| C — Logic (lower right) | NUCLEO and SWEXAI-CTRL | Insulated standoffs/carriers, USB access and strain relief |
| Bottom | X1/X3 motor domain on left; X2/X4–X7 field/signals on right | DIN terminal rail, segregated entry, labels and spare terminals |
| Door | S1 motor ON/OFF, S2 latching E-stop, S3 momentary RESET | Locate for unobstructed access; verify actual cutouts, contact-block rear clearance and flexible door harness |

The 500 × 400 × 200 mm dimension is the **nominal external cabinet envelope**. Internal backplate outline and component rectangles in the drawing are illustrative allowances, not measured footprints. Reserve ~25–30% spare space as a target; actual fit, heat dissipation and component clearances are not yet established. Select enclosure and qualified K1/F2/D1 first, obtain the mounting drawings and measure the PCB/NUCLEO/TB6600, then prepare a dimensioned drill/rail schedule if needed. No drilling or purchase approval is implied.

### External equipment and wiring separation

Keep the Mean Well in a properly guarded supply enclosure and the Korad and PC outside the cabinet. No 230 V wiring or heater in this cabinet. Bring motor supply and motor phase wiring through the power-side entries; bring field and sensor signals through separate entries. Do not join the independent supply returns or isolated PCB domains without a verified design. Inspect bonding where required, door harness slack and cable gland sizes. The physical arrangement does not change the [A/B electrical topology](reference_schematics.md).

## Functional layout (text reference)

```text
+------------------------------------------------+
| A: MOTOR POWER      | B: RELAY CONTROL          |
| F1, K1 (one relay)  | F2, D1 near K1 coil       |
| TB6600 on plate     |                           |
|                     | C: NUCLEO + CTRL PCB      |
| Separate wiring ducts; power vs signal          |
| DIN rail: X1 X2 X3 ... terminal blocks           |
| Bottom cable glands / strain relief             |
+------------------------------------------------+
Door: S1 MOTOR ON/OFF | S2 E-STOP | S3 RESET
External: Mean Well (guarded), Korad, PC, NEMA23
```

K1 physically mounted once; coil and AUX are Circuit B. D1 mounted close to K1. S1 does not substitute for independent stopping. TB6600 screwed to plate with ventilation, PCB/NUCLEO on standoffs or carrier; verify manufacturer clearances and temperature.

| Terminal | Allocation (proposed) |
|---|---|
| X1 | Mean Well +24 V / 0 V |
| X2 | Korad field +24 V / GND_FIELD |
| X3 | A+, A−, B+, B− motor |
| X4 | Proximity supply/return/signal |
| X5 | PT100 three-wire |
| X6/X7 | Reserved |

Use labeled W01–W18 from [schematics](reference_schematics.md). Keep separate power domains; separate power and signal ducts. Proposed motor 1.5 mm² and control 0.75 mm²; qualify ampacity, termination and fuse coordination. Wire color conventions internal only; reserve green/yellow for PE. Verify grounding/bonding and guard mains.

Equipment and procurement: see [inventory](electrical_components_and_purpose.md). Proposed accessories: enclosure, 2–3 rails, duct, terminal blocks/end stops, cable glands, ferrules/crimper, wire labels, standoffs. Existing inline F1 may use secured mounting; do not assume DIN conversion required.

Assembly order: layout dry fit → rails/duct → controls → A/B unpowered wiring → inspection/continuity → relay tests with driver disconnected → C → safety gate before motion. No mains/heater work authorized.
