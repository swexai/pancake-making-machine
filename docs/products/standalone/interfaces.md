# Standalone V1 interface register

**Status:** Draft; physical pinout and ratings must match actual board and selected parts.

| Boundary | Contract / current evidence |
|---|---|
| MCU ↔ carrier | NUCLEO-F446RE; GPIO, PWM, SPI and power domains; logic supply harness CN6:4 -> J13:1, CN6:5 -> J13:2, CN6:6 or :7 -> J13:3 (actual ground pin/harness pending); GPIO mapping pending |
| Carrier ↔ TB6600 | J12_1 pins 1/2 PUL+/-, 3/4 DIR+/-, 5/6 ENA+/-; positives +5V_CONTROL, negatives U10 outputs 18/17/16; actual board, driver input current and ENA polarity not fully qualified |
| Driver ↔ NEMA23 | A+/A− black/green; B+/B− red/blue, reported wiring; see schematic |
| E-stop ↔ carrier | J2:1 FIELD_ESTOP_SW, :2 GND_FIELD. Separate suitable NC monitoring contact or reviewed alternative required; S2 second contact is NO; unresolved. Not hardware stop |
| Power ↔ carrier | J_24V_INPUT1:1 +24V_IN, :2 GND_FIELD; J13:1 +3V3, :2 +5V_CONTROL, :3 GND_LOGIC. J_5V_INPUT1 shares J13:2/3 rails; accepted normal configuration uses J13 only, alternate input disconnected (ADR-009); carrier hookup pending review. Mean Well separate; do not bridge returns |
| RTD ↔ MCU | J18:1 FORCE+, :2 FORCE2/RTDIN+, :3 RTDIN-/FORCE-; J17 SPI/control harness. PT100 3-wire sensor/lead/configuration verification pending |
| Motor ↔ arm | Candidate 1:1 timing belt; torque, alignment and travel validation pending |
| Heater ↔ control | Normal heat command and independent high-limit path; actual power topology TBD |

See [inventory](development/electrical_components_and_purpose.md), [schematics](development/reference_schematics.md), [verification](verification/README.md). Preserve legacy IO mapping for comparison; do not treat as verified pin contract.

Detailed schematic-derived point-to-point proposal and source baseline: [reference V0.20, Circuit C](development/reference_schematics.md#c--embedded-control-and-monitoring). No physical or firmware pinout acceptance.
