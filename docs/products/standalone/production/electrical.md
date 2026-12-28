# Standalone V1 — production electrical architecture and packaging

**Document:** SWEXAI-HW-PROD-001 | **Rev:** 0.1 | **Status:** Concept / unverified targets

Goal: modern kitchen appliance, no external cabinet. Replace lab flexibility with integrated, serviceable, manufacturable electronics.

| Item | Bench | Production concept |
|---|---|---|
| Housing | 500×400×200 mm cabinet (40 L) | Rear service compartment, 250×180×100 mm target (4.5 L; ~89% lower volume) |
| Intermediate prototype | — | 300×200×120 mm (7.2 L) |
| Controller | NUCLEO + carrier | STM32 directly mounted, low-voltage PCB ≤150×100 mm target |
| Motor/driver | NEMA23/TB6600 | NEMA17 candidate and integrated driver, subject to torque and thermal qualification |
| PSU | Mean Well HDR-150-24 + Korad | Low-profile qualified 24 V PSU; no Korad |
| Wiring | DIN rails/terminal blocks | Locking connectors and prefabricated harness |
| Safety | Provisional external K1 circuit | Independently effective qualified stopping, not necessarily same relay |
| Operator interface | Industrial controls | Integrated panel; protective functions retained |

```text
 Rear compartment (illustrative, not to scale)
 +----------------------+----------------------+
 | LOW VOLTAGE          | GUARDED MAINS BAY    |
 | STM32 + stepper IC   | AC input protection  |
 | DC protection + RTD  | 24 V supply          |
 | Sensor/HMI connectors| Heater switch/cutoff |
 +----------------------+----------------------+
 Thermal barrier from plate, moisture/food separation,
 strain relief, service access and qualified clearances.
```

```mermaid
flowchart TD
 AC[AC input] --> Protection[Input protection]
 Protection --> PSU[24 V PSU]
 Protection --> Thermal[Independent thermal protection and heater switching]
 PSU --> LV[DC protection and controller]
 LV --> Sensors[RTD and sensors / HMI]
 LV --> Driver[Motion driver]
 Stop[Independent motor stopping function] --> Driver
 Driver --> Motor
 Thermal --> Plate[Heater / baking plate]
```

PCB concept: MCU/SWD, 24/5/3.3 V regulation, STEP/DIR abstraction, driver and heat dissipation, MAX31865, connectors, fault monitoring and independent hardware protection as required. Keep mains heater switching physically separate. DRV8825 and Mean Well LRS-100-24 were illustrative candidates; verify actual voltage/current/inrush, derating, EMC, temperature, enclosure and compliance before selection. No production part selected here.

DFM/DFT: keyed connectors, strain relief, repeatable assembly, test points, programming and functional test fixture, serviceable protection, traceable BOM and PCB revision. Validate heat transfer from plate, airflow, spill ingress, touch temperatures, insulation, fault behavior and food-contact separation. Dimensions are targets, not verified fits. See [safety](../safety/README.md) and [motor analysis](../../../platform/motion/motor_selection_standalone_vs_industrial.md).

Roadmap: current Rev 0.1 bench → complete functional prototype → compact engineering prototype → production-intent electrical design → validated manufacturing release. No revision numbers assigned beyond existing bench PCB.
