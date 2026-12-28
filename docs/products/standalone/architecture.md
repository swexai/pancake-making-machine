# Standalone V1 architecture

**Status:** Draft / design direction | **Scope:** household single-station machine

Stakeholders: operator, maintainer, developer, manufacturer. Concerns: cooking quality, safety, cleanability, compactness, reliability, cost and testability.

```mermaid
flowchart LR
  HMI --> MCU[Controller]
  MCU --> Motion[Theta motion]
  MCU --> Heat[Temperature control]
  Sensors --> MCU
  Motion --> Arm[Rotating seven-outlet arm]
  Tank[Gravity-fed batter] --> Arm
  Arm --> Plate[Stationary baking plate]
  Heat --> Plate
  Protect[Independent protective functions] --> Motion
  Protect --> Heat
```

Plate stationary, nominal diameter 300 mm. Arm approximately 160 mm, seven nozzles, limited reversible rotation; no pump or radial transfer for initial V1. Cover/guard design remains open. Bench: NUCLEO-F446RE + SWEXAI-CTRL Rev 0.1 + TB6600/NEMA23, Mean Well motor supply and Korad PCB test supply. Production: compact integrated electronics and smaller motor candidate, pending sizing and safety.

Architecture views: [development wiring](development/reference_schematics.md), [production electrical](production/electrical.md), [mechanical](production/mechanical.md), [interfaces](interfaces.md), [safety](safety/risk_assessment.md). Shared controller direction is [platform architecture](../../platform/architecture.md); variant decisions in [ADR register](../../adr/README.md). This is not a released design.
