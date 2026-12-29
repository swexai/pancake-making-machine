# SWEXAI Injera Making Machine — Safety Architecture Analysis
**Document:** SWEXAI-SAFE-ARCH-001 · **Revision:** 0.2 · **Recorded:** 2026-12-25  
**Status:** Preliminary architecture decision; **NOT safety-approved**  
**Variants:** Standalone/home-use V1 (active development); industrial/multi-plate V2 (future)

## 1. Decision and scope

SWEXAI will implement **variant-appropriate safety hardware** while retaining shared application/controller architecture where feasible:

- **Standalone V1:** one stationary ~300 mm baking plate, rotating ~160 mm dispensing arm with seven nozzles, one NEMA23/TB6600 theta axis, gravity-fed batter. Favor simple, maintainable, independently effective protections tailored to demonstrated hazards. Do **not** make a dual-channel safety PLC/controller and contactor a blanket requirement without a risk assessment.
- **Industrial V2:** multiple stations and motion channels; separately assess safeguarding, emergency-stop performance, access control, and coordinated stopping. A monitored safety controller and contactors or appropriately rated safe drives may be needed depending on required performance.
- **Common platform:** STM32 controller/firmware, modular I/O and deployment configuration may be shared; **safety-critical hardware is not assumed interchangeable** or reducible to firmware settings.

This is an architectural direction, **not** a declaration that V1 qualifies for any regulatory exception or that a single contact is sufficient for its eventual design.

## 2. Context and current V1 prototype

- Controller: STM32 NUCLEO-F446RE; STEP PB3 / TIM2_CH2, DIR PB4, ENA PB5 via ULN2803; TB6600 9–42 VDC; STEPPERONLINE 23HS32-4004S, 4.0 A/phase, 2.4 N·m.
- Motor driver configured (operator-reported) for 1/8 microstepping, 3.0 A setting, with 24 V Mean Well HDR-150-24 supply.
- Current motor-power branch: Mean Well +24 V → 10 A / 32 VDC ATO fuse and holder → Würth 471006268142 manual switch → TB6600 DC+; DC− return. Static continuity/polarity checks passed. **The fuse/source fault coordination and switch response to capacitive inrush are not qualified.**
- Existing two-NC mushroom contact reported with NC released = continuity, pressed = OL; one contact wired to isolated PCB digital input J2/PC817/STM32 PA0.
- PCB field input supply: `J_24V_INPUT1` pin 1 +24V_IN, pin 2 GND_FIELD; J2 pin 1 switched 24 V monitoring input, J2 pin 2 GND_FIELD. The 24 V field monitoring branch **has not been energized** during the latest checks.
- Firmware observed `g_fault_status.fault_flags = 1` (`FAULT_ESTOP`), blocks normal motion; `SIMULATION_MODE = 1`. No powered motor rotation or hardware E-stop performance test has been completed.
- The prototype motor is resting separately on the bench; **it must be secured** before any powered movement.
- Heating hardware and independent temperature-limit protection have not yet been implemented/qualified.

See [PCB verification records](../verification/rev0.1/README.md) for precise measured evidence and caveats.

## 3. Safety objectives and hazards

| Hazard / fault | V1 design objective | Preferred engineering direction (subject to analysis) |
|---|---|---|
| Unexpected arm rotation / fingers in sweep | Prevent contact and unexpected startup | Guard or enclosure; appropriate access restriction/interlock where needed; deliberate start |
| Firmware freeze / unexpected STEP pulses | Stop hazardous motion independently of main MCU | Suitably rated **independent motor-energy removal or validated safe-stop path** |
| Release of stepper holding torque | Avoid dropped, drifting, or coasting parts | Determine mechanical response when power removed; retain support/guarding, consider alternative stopping method if necessary |
| Re-energization after stop/fault | No automatic restart | Manual reset of safety function (where applicable) **plus separate deliberate start**, with verified default-off outputs |
| TB6600 DC faults/inrush | Prevent wire/fire hazards | Rated conductors, connectors, wiring insulation, appropriate branch protection and switching ratings |
| Excessive baking-plate temperature | Prevent overheating/fire even on MCU or sensor failure | **Independent high-limit thermostat / thermal cutoff**, appropriately rated heater disconnection, noncombustible construction |
| Contact with hot plate and heater wiring | Avoid burns and electric shock | Thermal barriers/insulation, protective earth where applicable, finger-safe enclosure, thermal spacing, electrical protection |
| Sensor open/short or heater stuck on | Detect and bring system to safe state | Thermometry plausibility and faults; independent thermal cutoff for dangerous faults |
| Access to moving/hot mechanism | Avoid use by children or bystanders | Stable guarded appliance and clear operation/cleaning constraints |

**Stopping concept:** Immediate removal of driver supply is a candidate for V1; it is **not automatically safe**, because motion may coast and the stepper loses holding torque. Evaluate whether controlled deceleration plus independent energy removal, or another device, is required. A plain 24 V disconnect does not isolate a separate mains-powered heater.

## 4. Functional decomposition

### 4.1 Normal control (STM32; not safety-rated)

- Routine STOP: stop STEP generation under application control; appropriate enable/disable command; maintain valid motion state.
- Fault indication: receive J2/PC817 signal and latch faults; require intentional fault clearance and new start.
- Limits: firmware can provide additional diagnostics, but cannot be the *only* protection from hazardous motor motion or heater overheating.

### 4.2 Independent V1 motor stopping (selected design principle; hardware implementation TBD)

- Provide an accessible, mechanically latching operator stop/off control and a **verified means to interrupt hazardous motor energy independently of STM32 logic**.
- A suitably **DC-rated direct power-disconnect switch** may be a simpler V1 solution **if verified** for DC voltage, input-capacitor inrush, fault interruption/coordination, applicable stop performance, mechanical durability and environmental conditions.
- If the existing mushroom contact blocks cannot meet those conditions, use a rated separate power switch, relay/contactor or equivalent with an appropriate control architecture. Do **not** run the TB6600 motor current through an unqualified PC817-input NC contact.
- Preserve the existing manual power switch for ordinary isolation, but **do not claim it is an emergency-stop device** without evidence. A manufacturer's DC resistive rating does not automatically qualify switching a capacitive stepper-driver input.
- Whether an emergency-stop function/button is required for a domestic configuration requires a product-specific hazard and standards assessment. An emergency-stop actuator, when fitted, is supplementary and does not replace guarding or other protective measures.
- If both existing NC contacts are needed for a monitored two-channel safety function, do not dedicate one to J2; instead monitor an isolated auxiliary/status output of the final safety arrangement. Contact usage is **TBD**.

### 4.3 Independent V1 heating protection (required architectural principle)

- Implement an independent high-temperature limiter/cutoff that removes heater energy on dangerous overtemperature **even if STM32, main temperature control or its switching output fails**.
- Select heater switch and cutoff according to actual heater supply (possibly mains), leakage, load characteristics, foreseeable faults and temperatures.
- Provide protective earthing, insulation, enclosure, strain relief, overcurrent protection and accessibility safeguards as applicable; do not extend the TB6600 24 V disconnect concept to a mains heater without a separately designed circuit.
- Validate probe-disconnection, stuck-on heater switch, thermal overshoot, cool-down and reset behavior before any heater energization.

## 5. Conceptual block architecture (not installation wiring)

```text
             Protected 24 V supply
                       |
        Independent rated motor-power stop/off path
                       |
                 TB6600 DC+ / DC-
                       |
                   NEMA23 axis
                       ^
STM32 PB3/PB4/PB5 -> ULN2803 -> PUL/DIR/ENA

Operator stop/status ───> optional isolated PCB PC817 input ──> STM32 fault logic
                         (monitoring only; not motor-power interruption)

Protected heater supply ──> heater control switching ──> heater
          |                         |
          +── independent high-limit thermal disconnect ──+
              (must be able to interrupt heater energy)
```

This diagram **does not** specify conductor sizes, contact ratings, exact safety wiring, protective-earth paths, thermal cutoff placement or full fail-safe topology. Final schematics require their own review.

## 6. V1 vs V2 architectural comparison

| Aspect | Standalone/home-use V1 | Industrial/multi-station V2 |
|---|---|---|
| Machinery layout | One hot plate; one rotating dispense arm | Multiple plates/axes; possible transfer mechanisms |
| Hazard reduction first | Stable enclosure, arm/heat guarding, mechanical design | Industrial guards, zoning, access control |
| Motor stop hardware | Simplest independently effective rated mechanism justified by hazard analysis | Potential dual-channel architecture and monitored power removal/safe drive functions |
| Hardware safety controller | Not presumed necessary | Evaluate required performance; likely beneficial for multiple hazards |
| MCU monitoring | Auxiliary status and restart logic | Auxiliary diagnostic and supervisory monitoring |
| Heater protection | Independent overtemperature limit | Independently protected zones and coordinated safe states |
| Restart | Deliberate start after power/stop/fault restoration | Controlled reset/zone restart sequencing |
| Validation | Household-specific functional/electrical/thermal tests | Industrial safety-performance and system integration validation |

## 7. Standards and regulatory assessment — open, not decided

The intended use in Sweden/EU requires formal classification of the **actual finished product** (household appliance, machinery, or another category) before sale/CE assessment. Review applicable EU legal acts and harmonized standards, potentially including the EN IEC 60335 family for relevant household appliances, and machinery safety standards when applicable. Machinery Regulation (EU) 2023/1230 applies from **20 January 2027**; whether it applies to a given variant depends on exclusions, intended use and product scope. This note does **not** assert regulatory conformity, prescriptive emergency-stop requirements or a required safety performance level. Seek competent electrical/product-safety review.

## 8. Decisions, alternatives and unresolved items

**Agreed:** Architect safety separately for standalone and industrial variants; choose risk-proportionate protections for V1; retain core controller/software commonality; thermal high-limit must not depend solely on MCU.

**Not yet selected:** Direct motor disconnect vs relay/contactor, exact mushroom role, enclosure and access-interlock detail, stop category/behavior, reset interface, heater power architecture, safety performance targets.

**Rejected as automatic baseline for V1:** Mandatory dual-channel industrial safety relay/PLC plus power contactor **without** product-specific evidence that it is needed. This is not a rejection of those components if evaluation later demonstrates a need.

## 9. Pre-power / release gates

1. Obtain manufacturer/model/markings and DC breaking/load ratings of the existing mushroom switch/contact blocks; do not infer suitability from terminal numbers or continuity PASS.
2. Document motor-driver supply input characteristics, capacitive inrush, switching DC ratings, fuse holder and coordination, wiring and actual assembled power paths.
3. Secure motor and isolate the mechanical arm during benchtop rotation. Define a physically accessible, independently effective means of removing power; verify it in a controlled safety plan.
4. Functional-test protected 24 V field supply, J2/PC817-to-PA0 changes upon pressing/releasing NC contact, fail-open behavior, fault latch and reset. Do not bypass `FAULT_ESTOP`.
5. Characterize TB6600 optocoupler input current/ENA polarity and controlled motor rotation, stop and no-unintended-restart behavior.
6. Before heater tests: complete independent thermal protection, safe electrical wiring and thermal fault validation.
7. Update schematics/BOM, test records, risk assessment, test sign-offs and final product standard selection before making safety or CE conformity claims.

**Hold point at record date:** TB6600 remains OFF, E-stop field supply not functionally powered, no first rotation completed, and overall PCB/machine release **NOT APPROVED**.

## 10. Decision trace

- [ADR-003 — Variant-specific safety](../../../adr/ADR-003.md)
- [System architecture](../../../platform/architecture.md)
- [Verification and validation record](../verification/rev0.1/SWEXAI_HW_VVR_001_v0.1.md)

**Next engineering action:** inspect exact E-stop contact-block markings and switch specification; determine whether a direct rated motor-power disconnect is feasible. Do not purchase an industrial safety relay solely on the basis of the earlier generic concept.

## 11. Development-specific deviation DEV-001 (2026-12-29)

See [ADR-007](../development/adr/ADR-007.md#dev-001--stage-limited-deferral-of-rst-01-implementation-2026-12-29). BC-B10 confirmed K1 energizes on release of E-stop with RESET held. The owner judges exposure low during manual development and requests deferral of production monitored-reset implementation. Manual release alone does not establish a safe state; reset, power restoration, contact faults and stale commands can re-enable energy. Risk rating not verified. Continue unpowered/isolated harmless-load activities only under this decision; a guarded, secured, uncoupled bare-motor test requires a separate competent review and satisfaction of existing protection/stop and restart gates. No arm/belt/heater, unattended use or production release on this basis. General risk-reduction reference: [HSE introduction to machinery safety](https://www.hse.gov.uk/work-equipment-machinery/introduction.htm) and [maintenance and isolation guidance](https://www.hse.gov.uk/work-equipment-machinery/maintenance.htm); guidance used for engineering principles, not a statement of applicable Swedish law. Review required when test configuration changes. RST-01 open; no change to BC-B10 result.
