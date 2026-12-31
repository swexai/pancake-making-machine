# SWEXAI Injera Making Machine — Electrical Components and Their Purpose

**Document:** SWEXAI-HW-COMP-001 · **Revision:** 0.15 · **Date:** 2026-12-31  
**Scope:** Standalone/home-use V1, current electrical bench commissioning with NEMA23, and future industrial V2 differences  
**Status:** Engineering inventory / working reference; **not a released BOM, circuit approval or safety certification**

## 1. How to use this document

This guide answers **what each electrical component is, why the machine needs it, where it belongs, and whether it is already installed or only proposed**. It complements (but does not replace) the actual KiCad schematic, assembly inspection, datasheets, purchasing records and verification test log.

**Status legend:** **Existing / bench-verified** = present with some reported checks; **Existing / unqualified** = available but final application rating or functionality not established; **Proposed** = not yet ordered; **Future** = for later development; **Resolve** = inconsistent source records or part number requires inspection.

The repository's historical [POC BOM](../../../specs/POC_HARDWARE_BOM.md) contains early concepts (including a batter pump and direct NEMA23 V1 motor). The **current architecture supersedes those concepts** for standalone V1: *gravity-fed batter, no pump in V1*, and a **smaller NEMA17 under evaluation for V1 production**; the acquired NEMA23 remains the **bench commissioning motor**. See [ADR-004](../../../adr/ADR-004.md).

**Current bench wiring reference (2026-12-29):** See [SWEXAI-BC V0.19 — Bench commissioning reference schematics](reference_schematics.md) for Circuits A and B, including the shared Mean Well motor/relay supply, separate Korad PCB test supply, K1 main/auxiliary/coil connections, proposed fuse ratings and safety holds. The overview below is a broader system-level architecture, not the current point-to-point bench wiring.

## 2. Functional electrical architecture

```text
                       AC mains input [future guarded installation]
                                   |
                  Mean Well HDR-150-24 (24 V DC source)
                                   |
                    +--------------+---------------+
                    |                              |
         Motor-power branch                 PCB field 24 V branch
   appropriately protected 24 V        independently assessed protection
                    |                              |
          independent stop/off path         J_24V_INPUT1 (+24V_IN)
                    |                              |
               TB6600 DC+/DC-               PC817 field input circuits
                    |                              |
            NEMA23 (BENCH ONLY)          J2 E-stop monitor and sensors

  PC/USB -> NUCLEO-F446RE -> STM32 PB3/PB4/PB5 -> U10 ULN2803
                                                       |
                                           J12_1 PUL/DIR/ENA
                                                       |
                                                     TB6600

  Separate protected 5 V CONTROL -> J_5V_INPUT1 -> driver input pullups
  STM32 3.3 V LOGIC -> MAX31865 SPI / PC817 logic-side interface

  PT100 RTD -> MAX31865 -> STM32 (actual sensor test pending)
  STM32 normal heater command -> heater switching [future]
  INDEPENDENT high-limit heater cutoff -> heater supply [future, mandatory design function]
```

**Important separation:** Mean Well 24 V branches supply **different loads**. `J_24V_INPUT1` is the PCB field-supply input, not a way to route TB6600 power current through the PCB. `J2` receives the **switched monitoring signal** from an E-stop contact; it does not itself interrupt motor power. `GND_FIELD` and `GND_LOGIC` are separate PCB domains; do not casually join them.

## 3. External power, motor and operator controls

| Component / model | What it is | Purpose and electrical function | Project role / status |
|---|---|---|---|
| **Mean Well HDR-150-24** | AC-to-24 V DC DIN-rail power supply (~150 W, nominal 6.25 A) | Converts mains into 24 V DC for motor driver and protected field branches; **does not** by itself guarantee downstream fault protection | **Existing**, motor branch wired but OFF during current tests; mains installation and protections require review |
| **Korad adjustable bench PSU** | Current-limited laboratory DC supply | Controlled, low-current PCB rail checks; not the final product supply | **Existing**, used for 24 V rail and 5 V diagnostic work |
| **Littelfuse 0287010.PXCN** | ATO automotive blade fuse, **10 A, 32 V DC** (reported) | Sacrificial overcurrent protection for motor-power wiring against certain faults | **Historical motor branch fuse**; current F1 reported 3 A, current F2 reported 10 A / 32 V DC; exact installed part identities unconfirmed. Coordination not qualified |
| **Littelfuse 0FHA0002ZXJ** | Inline ATO fuse holder | Mechanical/electrical mounting of DC fuse | **Existing**; connection/assembly checked, environmental and conductor ratings pending |
| **Würth 471006268142** | Manual rocker ON/OFF switch, reported **28 V DC / 10 A resistive** | Routine operator power switching / service isolation of TB6600 motor branch | **Existing**, unpowered OFF=OL / ON≈0.03 Ω; capacitive-driver inrush and safety-stop suitability **not established** |
| **CNAOM LA38 mushroom actuator; reported 11–12 / 23–24** | Latching red pushbutton; twist-to-release | Operator emergency-stop **command**; 11–12 NC, 23–24 NO (operator-reported retest PASS); J2 monitoring needs a separate suitable NC path | **Existing**; contact-type retest reported PASS (BC-P05-R1); labels `Ui=440 V`, `Ith=10 A`, `AC-15/DC-13` **do not establish a 24 V DC capacitive motor-load switching rating** |
| **Schneider ZB5AA3 + ZB5AZ101 (S3)** | Green spring-return 22 mm head + mounting body and **1 NO** contact (physical markings 3–4, operator-reported); equivalent to XB5AA31 | Separate manual RESET command | **Owned**, operator-reported 2026-12-28; assembly and DC control-load qualification pending |
| **K1 Schneider LC1D12BL** | Contactor, 24 V DC low-consumption coil, 3 NO main poles, 1 NO + 1 NC auxiliary | Intended independent motor-power interruption in a qualified stopping arrangement | **Purchased**, operator-reported 2026-12-28; 12 A AC-3 rating does not qualify DC interruption, capacitive inrush or contact configuration; stop/restart validation pending |
| **D1 — K1 integrated suppression** | Built-in bidirectional peak-limiting diode suppressor | Limits coil turn-off transient; affects release behavior | **Included** in LC1D12BL per manufacturer; no separate D1/socket purchase; verify release timing and safe stopping |
| **RESET hardware / holding contact** | NO momentary RESET button plus auxiliary/holding contact, or more appropriate safety control architecture | Requires deliberate reset after stop or power loss; must **not** substitute for separate application START | **Conceptual**, not assembled; holding circuit does not automatically diagnose welded main contacts |
| **Motor branch conductors** | Reported 1.5 mm² flexible stranded copper with suitable crimp ferrules | Carry protected 24 V motor supply | **Existing**, assembly continuity/polarity PASS; current, insulation, termination and enclosure design review pending |
| **Stepper driver TB6600** | External chopper stepper driver; labeled **9–42 V DC**; STEP/DIR/ENA opto input terminals | Uses STEP pulses to regulate current in the motor windings; DIR sets rotation sense, ENA controls driver output (exact active polarity unverified) | **Existing**; DIP SW2/SW5 ON, others OFF = reported **1/8 microstepping, 3.0 A setting**; motor power OFF, first rotation pending |
| **STEPPERONLINE 23HS32-4004S NEMA23** | 2-phase stepper, label **4 A/phase, 2.4 N·m holding torque** | Rotates dispensing arm (theta axis) during motor-control bench tests | **Existing; BENCH COMMISSIONING MOTOR**, reserved industrial V2 candidate; **not selected for home production** |
| **STEPPERONLINE 17HS19-2004S1 NEMA17** | Smaller 2-phase stepper candidate, nominal **2 A/phase, 0.59 N·m holding torque** | Potential lower-weight / lower-cost standalone production theta motor | **Proposed sizing candidate ONLY**, not ordered; check running torque, hose resistance, duty cycle and shaft/pulley changes |
| **Smaller STEP/DIR driver — TBD** | Adjustable-current stepper driver candidate | May match a NEMA17's required current, supply and thermal/noise constraints better than TB6600 | **Future standalone option**; do not drive a 2 A motor at the current TB6600 3 A setting |
| **Motor coil wiring** | Four phase leads; black→A+, green→A−, red→B+, blue→B− | Connect driver chopper outputs to respective windings | **Existing**; black/green ≈1.1 Ω, red/blue ≈1.1 Ω raw 2-wire readings, cross-phase OL; no powered motion yet |

**Procurement update (2026-12-28):** Operator confirms K1 purchased and both S3 components owned. No physical inspection, installation or test pass is implied. See [reference schematics](reference_schematics.md) for manufacturer references and provisional terminal allocations. F1 5 A candidate purchase unconfirmed; actual F2 5 A / 32 V DC reported 2026-12-29, not qualified; FH2 exact part and rating unconfirmed.

## 4. Control electronics on SWEXAI-CTRL Rev 0.1 PCB

The reference designators below are taken from the repository's [PCB-derived BOM](../../../../hardware/kicad/swexai_ctrl/export/SWEXAI-CTRL_Rev0.1_BOM_from_PCB.csv). That BOM contains **unverified part details and some conflicts with reported assembled hardware**: use it as design identification, not an accepted purchasing manifest.

| PCB ref / device | What it is | Role in circuit | Evidence / caution |
|---|---|---|---|
| **STM32 NUCLEO-F446RE** | Microcontroller evaluation board | Runs YASMIN firmware; executes motion sequences, reads sensors/faults, sends STEP/DIR/ENA and heater commands | **Existing**; USB startup and STEP PWM tested; currently `SIMULATION_MODE=1`; active `FAULT_ESTOP` |
| **U10 ULN2803A** | 8-channel open-collector Darlington driver array | Sinks TB6600 optocoupler input current on STEP/DIR/ENA; adapts MCU GPIO to external control input circuit | **Existing**; STEP/DIR/ENA electrical bench switching passed; TB6600 loaded-input compatibility not yet qualified |
| **U9 ULN2803A** | Second 8-channel low-side driver array | Drives suitable field output loads (for example relays/indicators) from MCU logic | PCB-listed; output current, clamp paths and load testing pending; cannot directly switch a mains heater |
| **U1–U8 and U12–U19 PC817** | 16 optocouplers on PCB BOM | Isolate/reproduce external digital input status at MCU logic levels; J2 assigned E-stop monitoring input | PCB-listed; J2 NC wiring and apparent resistance tested, **not** powered 24 V-to-PA0 transfer |
| **U11 MAX31865** | Precision RTD-to-digital IC (assembled unit identified as MAX31865AAP+, SSOP-20) | Converts PT100 resistance into SPI-readable measurement/fault information | Reversible SPI configuration register test **PASS**; no physical PT100 temperature test yet |
| **U21 DC/DC 24 V → 5 V regulator** | Buck/converter module for `+5V_FIELD` from protected 24 V rail | Supplies 5 V to field-side circuits | **Resolve assembly identification**: PCB-derived BOM lists **TRACO TSR1-2450E** while commissioning report calls U21 **RECOM R-78K5.0-1.0**. Reported field-rail output ≈5.05–5.06 V, including 100 Ω load; physically inspect marking and reconcile KiCad/BOM |
| **F1 500 mA fuse** | PCB-mounted 5×20 mm fuse | Part of PCB field-power protection path | PCB BOM lists 500 mA; **installed fuse DC breaking rating/fault coordination not qualified** |
| **D1 SS14** | Schottky diode | Input power-path protection / low-drop direction control (schematic topology must determine exact role) | PCB-listed; not a substitute for fuse |
| **D2 SMBJ30CA** | Bidirectional TVS diode | Suppresses certain supply transients / surge spikes | PCB-listed; exact protection coordination/energy handling not verified |
| **D4–D11 1N4148** | Small-signal diodes | Digital input conditioning/protection as connected in input sheet | PCB-listed; verify function/path per schematic before asserting fault rating |
| **C1 10 µF 50 V; C2 100 nF** | Bulk and high-frequency bypass capacitors | Supply filtering / local stabilization | PCB-listed; confirm installed polarity/orientation where applicable |
| **C4–C11 100 nF** | Channel capacitors | Input signal filtering and noise suppression | PCB-listed |
| **C_RTD1, C_DVDD1, C_VDD1 100 nF** | RTD/IC bypass capacitors | Decouple MAX31865 supply/reference rails | PCB-listed |
| **RREF1 430 Ω, 0.1%, 25 ppm/°C** | Precision reference resistor | Reference for MAX31865 RTD resistance conversion | PCB-listed; physical RTD accuracy still unverified |
| **R1 4.7 kΩ** | Resistor | PCB power/indicator-related path per schematic | PCB-listed; do not infer location without schematic trace |
| **R2/R3/R6/R8/R10/R12/R14/R16 4.7 kΩ** | Input resistors | Limit current in external optocoupler/input circuits | PCB-listed; **0.5 W** in BOM with **0805 footprint** deserves purchasing/power-rating reconciliation |
| **R4/R5/R7/R9/R11/R13/R15/R17 10 kΩ** | Pull-up resistors | Establish defined logic level on optocoupler logic outputs | PCB-listed |
| **R18–R25 470 Ω** | Output-channel resistors | Set/control current in field output input-driver pathways | PCB BOM says **470 Ω**, older hardware README says **1 kΩ**; reconcile assembled parts and schematic |
| **D3 LED** | Status indicator diode | Visual indication of electrical state, according to schematic | PCB-listed; exact function to confirm on drawing |

### What the terms mean

- **Fuse:** Melts under specified overcurrent conditions; not an ON/OFF switch, and its ability to clear a fault depends on source current and breaking rating.
- **Circuit breaker:** Resettable overcurrent device; requires correct DC voltage, trip curve, interrupt rating and source coordination.
- **Relay/contactor:** Electromagnetic switch; low-power coil controls separate power contacts. An **ordinary** relay is not intrinsically a validated safety contactor.
- **Optocoupler (PC817):** Transfers signal using light between galvanically separated circuits; does **not** by itself remove hazardous motor energy.
- **ULN2803:** A transistor sink array, not a stepper motor phase driver; the TB6600 handles winding current.
- **TVS:** Transient suppression component, not overload protection.
- **Regulator:** Produces stable lower voltage from higher rail; does not replace fuse/short-circuit protection.
- **SSR:** Semiconductor switch suitable for some heater control topologies, but a failed-short SSR must be addressed with independent thermal protection.

## 5. Physical connectors and domains

| Interface | Function | Key wiring / notes |
|---|---|---|
| `J_24V_INPUT1` | PCB 24 V field supply input | Pin 1 `+24V_IN`; pin 2 `GND_FIELD`; this is **not TB6600 motor power** |
| `J_5V_INPUT1` | PCB 5 V control supply | Independent logic/control supply input; voltage budget, returns and USB backfeed to be reviewed |
| `J2` | Isolated E-stop field input (assigned channel) | Pin 1 switched +24 V from E-stop NC contact; pin 2 `GND_FIELD`; PC817 drives an MCU input (reported PA0) |
| `J3–J9` | Other isolated digital inputs | Intended for cover, proximity and other sensors; assignments and sensor logic to be finalized |
| `J12_1` | Theta/axis-A driver control | Pin 1 PUL+, 2 PUL−, 3 DIR+, 4 DIR−, 5 ENA+, 6 ENA−; + sides at 5 V, ULN2803 sinks − sides |
| `J12_2` | Axis-B driver control | Reserved for radial/transfer motion; not needed by initial one-plate standalone configuration |
| `J10/J11` | Field outputs | Connector groups for switched external loads as supported by U9 circuit |
| `J13` | MCU power header | Logic/power interface to NUCLEO; power domain/backfeed review required |
| `J14` | MCU motion header | STM32 STEP/DIR/ENA logic to PCB |
| `J15/J16` | MCU digital I/O headers | Interface input/output signals between STM32 and carrier |
| `J17` | MCU temperature header | SPI interface between STM32 and MAX31865 |
| `J18` | Three-wire PT100 interface | Temperature sensor wiring for plate (pending real sensor test) |
| `GND_FIELD / GND_LOGIC` | Separate electrical return domains | Do not connect directly without reviewing the isolation design and intended grounding architecture |

## 6. Sensors, heat and auxiliary equipment

| Component | Purpose | Status |
|---|---|---|
| **PT100 3-wire RTD sensor** | Measures actual baking plate temperature to regulate cooking | **Planned / sensor commissioning pending**; MAX31865 SPI works but no verified plate measurement |
| **Proximity / home-limit switch (PNP NC 10–30 V type mentioned)** | Detects reference/limit for arm or transfer axis | Candidate sensor; wiring voltage, PNP polarity, input mapping and mechanical location to be verified |
| **Heating element / heated plate** | Delivers cooking heat | Not yet commissioned; final heater and voltage/power spec unconfirmed |
| **Heater SSR or rated switching device** | Normal MCU-controlled heater on/off actuation | Future, must be matched to actual heater load; **not** a sufficient independent safety disconnect by itself |
| **Independent high-limit thermostat / thermal cutoff** | Cuts heater energy even if STM32, RTD path or SSR fails dangerously | **Mandatory architectural protection; not yet procured or qualified** |
| **Cover switch / guard interlock** | Detects unsafe access to moving/hot components | Future, based on guarding/risk assessment; not yet verified |
| **Protective earth, AC entry protection and enclosure** | Protects against accessible live metal, short circuits, heat and wiring damage | Future complete machine design; must be reviewed before mains/heater operation |
| **Gravity-fed batter valve** | Controls batter flow without pump in V1 | Mechanical/fluid-control choice; electrical drive requirements not yet specified |
| **Pump** | Early POC concept, *not part of current gravity-fed standalone V1 architecture* | Historical BOM only; do not purchase solely on that BOM |

## 7. Bench-only vs standalone V1 vs industrial V2

| Function | Current bench test | Standalone/home V1 | Industrial V2 |
|---|---|---|---|
| Controller | NUCLEO + SWEXAI-CTRL PCB | Shared architecture / optimized packaging | Shared or scalable controllers |
| Theta motor | **Existing NEMA23** | **NEMA17 candidate; not final** | Existing NEMA23 candidate; sizing TBD |
| Driver | **Existing TB6600** | Appropriately sized driver, TBD | TB6600 or industrial driver, TBD |
| Power | Mean Well 24 V and Korad testing PSU | Sized protected supply | Industrial distributed power architecture |
| Emergency hardware | **Not yet safety-commissioned** | Simplified, independently effective, risk-assessed stop | Scaled/monitored safety architecture |
| Thermal | MAX31865 SPI verified; no heater | Independent high-limit protection | Independent multi-zone protections |
| Batter dispensing | Gravity-fed concept | Gravity-fed | System-specific, TBD |
| Extra motion axis | No Axis B required | No Axis B initially | Optional transfer / multi-station |

## 8. Procurement and verification tracker

| Item | Purchasing state | Critical next action |
|---|---|---|
| Mean Well HDR-150-24, Korad, NUCLEO, TB6600, NEMA23 | **Owned** | Reuse for controlled bench commissioning |
| Littelfuse ATO fuse/holder + Würth manual switch | **Owned / wired** | Validate DC protection coordination and input inrush switching |
| CNAOM LA38 latching E-stop | **Owned** | Obtain *contact-block* DC operational rating; verify intended independent stop circuit |
| S3 ZB5AA3 + ZB5AZ101 | **Owned** | Confirm physical assembly and NO contact behavior |
| K1 LC1D12BL | **Purchased** | Validate DC making/breaking, capacitive inrush, contact configuration, failure modes and reset circuit |
| D1 integrated K1 suppression | **Included** | Confirm release time; no separate D1 or relay socket |
| F1 / F2 / FH2 | **Actual F1 3 A; F2 10 A / 32 V DC reported 2026-12-30; qualification pending** | F1 DC voltage rating, installed fuse identities/breaking ratings and holder suitability open. Prior 5 A F1 and 1 A F2 candidates remain unqualified; F2 10 A must not be assumed suitable for coil-branch protection |
| NEMA17 standalone production motor | **Do not purchase yet** | Validate motor running torque and mechanical sizing |
| Heater, SSR, high-limit protection | **Not yet selected** | Define heater supply/load and thermal safety architecture |

## 9. Important open discrepancies and safety holds

1. **U21 physical part number conflict:** KiCad/BOM TRACO TSR1-2450E vs commissioning notes RECOM R-78K5.0-1.0. Confirm actual installed component.
2. **Output resistor value conflict:** PCB BOM R18–R25 = 470 Ω, old hardware document = 1 kΩ. Inspect actual PCB/schematic.
3. **Early historical POC document** assumes pump and NEMA23 for production V1; current agreed architecture uses gravity feed and examines NEMA17 instead.
4. **K1 and S3 acquired but not qualified.** Inspect actual components and resolve protection, DC switching, stop/restart and integrated suppression timing before powered motor verification.
5. **Driver and PCB 24 V branches require separate protection/ratings review.** DC continuity or OL resistance does not certify dielectric isolation or fault protection.
6. **Firmware `FAULT_ESTOP` is active, motor is unpowered**, and no independent hardware stop has been validated. Do not bypass the safety interlock to produce rotation.
7. **No heater power-up** until suitably qualified supply, physical protection, thermal limiting, and mains wiring are designed and reviewed.

## 10. Repository references

- [System architecture](../../../platform/architecture.md)
- [Standalone safety architecture](../safety/risk_assessment.md)
- [Motor selection / sizing](../../../platform/motion/motor_selection_standalone_vs_industrial.md)
- [PCB verification and commissioning records](../verification/rev0.1/README.md)
- [PCB-derived component BOM](../../../../hardware/kicad/swexai_ctrl/export/SWEXAI-CTRL_Rev0.1_BOM_from_PCB.csv)
- [Historical POC hardware specification](../../../specs/POC_HARDWARE_BOM.md)

**Release status: NOT APPROVED.** This is a component reference to support design, selection and commissioning; all purchase and safety decisions require exact part/specification verification.

**Control wiring update (2026-12-29):** Operator reports 1 mm wire, interpreted provisionally as 1.0 mm² nominal conductor cross-section. Verify marking and terminal/insulation suitability. This does not qualify F2 or authorize energization.

**S2 photo review (2026-12-29):** CNAOM LA38 markings Ui 440 V, Ith 10 A, AC-15, DC-13 and GB/T 14048.5 visible. The DC-13 operational current at 24 V and direct-opening suitability are not established by these markings; see verification report. F2 voltage rating now reported 32 V DC.

**S2 operational-current update (2026-12-29):** Operator reports 5 A DC-13, provisionally interpreted at 24 V DC. Manufacturer voltage-specific rating for this exact block remains unverified. No safety or protection qualification implied.

**Terminal identity hold (2026-12-29):** Operator's latest report names S3 terminals 11–12 and 23–24; earlier reported S3 3–4 and S2 11–12/23–24. Retain historical allocation pending clarification, with no wiring change or power-on authorization. See reference schematic V0.15.

**PSU1 terminal allocation (2026-12-29):** Agreed A: terminal 5 (+V), 3 (-V); B: terminal 6 (+V), 4 (-V). Shared 24 V output, combined 6.25 A nominal at 230 V AC; no independent outputs. [Manufacturer datasheet](https://www.mean-well.ru/uploads/files/datasheets/HDR-150-24.pdf). See [reference V0.16](reference_schematics.md). Physical verification and protection qualification remain open.

**Latest actual fuse baseline (2026-12-30):** F1 3 A and F2 10 A / 32 V DC per operator. Supersedes earlier values, no approval. F1 voltage rating not separately confirmed; previous part numbers not assigned to the newly reported fuses. See V0.19 and verification report.

**Logic supply decision (2026-12-30):** [ADR-009](adr/ADR-009.md) accepts USB-powered NUCLEO via J13 as normal development source; J_5V_INPUT1 reserved for separately reviewed alternative mode, normally disconnected. No hardware rework or new purchase; power budget pending.

**Bench instrument update (2026-12-31):** Operator reports using a UNI-T meter (UT131D presumed from procurement discussion) and measuring 8.98 mA on independent Test 2. Functional current-path check passed at this point; not a calibration or safety-rating qualification. Temporary low-voltage bench instrument after basic function cross-checks. Schneider IMT23002 remains suspect; fuse replacement/repair not confirmed. Brymen BM235 remains a recommended future instrument, purchase not confirmed.

**USB power tester (2026-12-31):** Operator provided [KJ-KayJI 2-in-1 USB tester, ASIN B07X3HST7V](https://www.amazon.com/dp/B07X3HST7V), identified as J7-C in a [third-party instruction manual](https://manuals.plus/asin/B07X3HST7V). Treated as identification of current bench tester; physical model marking not independently verified. Used for preliminary standalone NUCLEO power measurements (57 mA, 5.04 V reported). Voltage/current/power display supported; transparent USB data pass-through, low-current uncertainty and calibration not established. Verify communication in actual setup; no high-voltage use or transient qualification implied.

**USB tester functional update (2026-12-31):** Operator reports PASS after requested standalone NUCLEO serial command check through tester. Data communication functional in reported setup; USB speed/protocol coverage, exact tester marking and measurement accuracy not qualified.
