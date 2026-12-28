# Standalone V1 interface register

**Status:** Draft; physical pinout and ratings must match actual board and selected parts.

| Boundary | Contract / current evidence |
|---|---|
| MCU ↔ carrier | NUCLEO-F446RE; GPIO, PWM, SPI and power domains; actual MCU pin mapping pending reconciliation |
| Carrier ↔ TB6600 | J12_1 STEP/DIR/ENA pairs via U10 ULN2803; + sides at 5 V; input-current and ENA polarity not fully qualified |
| Driver ↔ NEMA23 | A+/A− black/green; B+/B− red/blue, reported wiring; see schematic |
| E-stop ↔ carrier | Separate NC monitoring contact to J2; powered field-to-MCU transfer pending; not hardware stop |
| Power ↔ carrier | Korad field test supply; motor Mean Well separate; do not casually bridge GND_FIELD/GND_LOGIC or PSU returns |
| RTD ↔ MCU | MAX31865 SPI, PT100 3-wire planned; SPI register test passed, physical RTD pending |
| Motor ↔ arm | Candidate 1:1 timing belt; torque, alignment and travel validation pending |
| Heater ↔ control | Normal heat command and independent high-limit path; actual power topology TBD |

See [inventory](development/electrical_components_and_purpose.md), [schematics](development/reference_schematics.md), [verification](verification/README.md). Preserve legacy IO mapping for comparison; do not treat as verified pin contract.
