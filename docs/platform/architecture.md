# Common technology platform — architecture direction

**Version:** 1.0
**Status:** Draft
**Target:** Revision A (Standalone Controller)

---

# 1. Purpose

This document defines the overall system architecture of the Injera Making Machine.

It describes:

- Product architecture
- Controller architecture
- Hardware architecture
- Software architecture
- Deployment architecture
- Scalability strategy

This document is the highest-level technical document for the project.

---

# 2. Design Philosophy

The project shall be designed as a configurable automation platform rather than a single-purpose machine.

The same hardware and software platform shall support:

- Standalone machine
- Sequential multi-plate machine
- Parallel multi-plate machine

through configuration rather than redesign.

---

# 3. Product Architecture

```
               Injera Machine

           +------------------+
           |     Controller   |
           +------------------+
                     |
     +-------+-------+-------+-------+
     |       |       |       |       |
  Motion  Heating  Dispense Inputs Outputs
```

The controller coordinates all machine subsystems.

---

# 4. Deployment Modes

## Standalone

One controller operates one baking station.

```
Controller

↓

One Plate
```

---

## Sequential

One controller operates multiple stations sequentially.

A shared dispensing mechanism is transferred between plates.

```
Plate 1

↓

Plate 2

↓

Plate 3
```

Transfer motion is enabled.

---

## Parallel

Each station operates independently.

```
Station 1

Station 2

Station 3
```

Transfer motion is disabled.

Each station has its own dispensing mechanism.

---

# 5. Controller Architecture

The controller consists of the following modules.

```
Power

Digital Inputs

Digital Outputs

Motion Control

Temperature

MCU Interface

Safety
```

Each module has an independent schematic sheet.

---

# 6. Motion Architecture

The controller supports two configurable motion channels.

## Axis A

Purpose:

Dispensing rotation (Theta).

Required in every deployment.

---

## Axis B

Purpose:

Transfer motion.

Examples:

- Shared dispenser movement
- Plate indexing
- Future expansion

Optional.

The firmware determines whether Axis B is used.

### Motor selection by product variant (decision 2026-12-25)

- **Bench commissioning (currently):** retain the purchased STEPPERONLINE NEMA23 23HS32-4004S with the TB6600; motor power remains **OFF** until safety commissioning gates are met.
- **Standalone/home-use V1:** evaluate a smaller NEMA17 motor, with 17HS19-2004S1 as an **unapproved candidate**. Selection requires arm/hose load, speed–torque, and thermal validation.
- **Industrial V2:** reserve the existing NEMA23 as a development candidate; motor sizing to be validated for industrial loads.

See [Motor Sizing Analysis](motion/motor_selection_standalone_vs_industrial.md) and [ADR-004](../adr/ADR-004.md).

---

# 7. MCU Interface

The controller shall not depend on a specific development board.

The MCU Interface is the contract between the controller hardware and the processor.

Revision A:

STM32 NUCLEO-F446RE

Revision B:

STM32F446RE directly mounted on PCB

Future:

Other STM32 families may implement the same interface.

---

# 8. Hardware Layers

```
Application

↓

Machine Functions

↓

MCU Interface

↓

STM32 HAL

↓

Hardware
```

---

# 9. Software Layers

```
Application

↓

Control System

↓

Motion

Thermal

Pump

Safety

↓

MCU Interface

↓

STM32 HAL
```

---

# 10. Safety

Safety shall always be independent from normal machine operation.

Safety functions include:

- Emergency stop
- Cover interlock
- Over-temperature
- Watchdog

Hardware safety shall always have priority over software.

**Variant-specific interpretation (2026-12-25):** The standalone/home-use V1 and future industrial V2 use a common control architecture, but their independent protective hardware is selected by a documented, product-specific hazard assessment. A two-channel industrial safety controller and contactor is **not automatically required** for V1; the appropriate DC-rated independent motor-power stopping arrangement, mechanical guarding, deliberate restart, and independent heater overtemperature cutout remain to be designed and verified. Firmware/PC817 E-stop monitoring alone is not a hardware safety stop. See [Safety Architecture Analysis](../products/standalone/safety/risk_assessment.md) and [ADR-003](../adr/ADR-003.md). **No powered motor/heater commissioning is authorized by this decision.**

---

# 11. Scalability

The architecture shall support:

Standalone

↓

Sequential

↓

Parallel

↓

Industrial Network

without redesign of the controller PCB.

---

# 12. Revision Strategy

Revision A

- NUCLEO-based
- Single controller
- Standalone validation
- Production-quality controller PCB

Revision B

- STM32 on PCB
- Optimized BOM
- Industrial enclosure

Revision C

- Multi-controller networking
- Industrial deployment
- Factory integration

---

# 13. Guiding Principles

1. One hardware platform
2. One firmware platform
3. Configurable deployment
4. Modular architecture
5. Design for debugging
6. Design for manufacturing
7. Design for scalability

> V1.7 scope: shared architectural direction, not evidence that the present controller is qualified for every deployment. Standalone V1 is active; industrial scaling remains unverified. Pump references are historical for V1; gravity-fed dispensing is current direction. See [standalone](../products/standalone/architecture.md).
