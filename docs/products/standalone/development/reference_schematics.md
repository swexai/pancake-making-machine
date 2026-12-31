# SWEXAI — Bench Commissioning Reference Schematics

**Document:** SWEXAI-BC V0.26 | **Date:** 2026-12-31  
**Scope:** Current standalone V1 development bench, NEMA23/TB6600 only.  
**Status:** Reference topology established; hardware qualification pending. **NOT APPROVED for powered motor commissioning or production use.**

This is the single reference for external bench wiring. Circuit A and Circuit B use the same PSU1 and the same physical K1. Circuit C is now documented below at schematic-derived interface level; actual assembly and monitoring design remain pending. The agreed bench routing concept adds six internal X8 signal disconnect terminals; see [bench setup Rev 0.5](bench_setup.md#x8--internal-signal-disconnecttest-interface). X8 is not a safety disconnect and does not change A/B. No PCB layout or firmware change is implied.

## Procurement update — 2026-12-28

Operator confirms purchase of Schneider Electric LC1D12BL (K1) and possession of ZB5AA3 + ZB5AZ101 (S3). These are the acquired hardware baseline, **not approved for powered motor use**. Physical labels, condition and terminal assignments must be checked before assembly.

K1 is a TeSys Deca contactor with a 24 V DC low-consumption coil, three NO main poles, one NO and one NC auxiliary contact, and integrated bidirectional peak-limiting diode suppression. No external D1 or relay socket is planned. S3 is equivalent to the complete XB5AA31: 22 mm green momentary head and one NO contact (physical markings 3 NO and 4, operator-reported 2026-12-29; previously described as 13–14).

| Device | Terminal markings | Proposed allocation |
|---|---|---|
| K1 | A1 / A2 | Coil; confirm polarity on actual unit |
| K1 | 1L1 / 2T1 | Candidate main pole in Circuit A only; DC contact configuration not approved |
| K1 | 3L2 / 4T2, 5L3 / 6T3 | Other main poles; final allocation depends on manufacturer DC switching guidance |
| K1 | 13 / 14 | NO auxiliary holding contact in Circuit B |
| K1 | 21 / 22 | NC mirror auxiliary contact; reserved for potential feedback; not wired in this baseline |
| S3 | 3 / 4 (physical labels) | Momentary NO reset contact |

Manufacturer references: [LC1D12BL specifications](https://shop.se.com/pro/ae/en/product/lc1d12bl-contactor-tesys-deca-3p-3no-ac-3-3e-440v-12a-24v-dc-low-consumption-coil-screw-clamp-terminals/), [TeSys D auxiliary terminal numbering](https://www.se.com/us/en/faqs/FA112430/), [coil terminal marking and polarity](https://www.se.com/us/en/faqs/FA121938/), [XB5 component assembly catalogue](https://productinfo.se.com/nadigest/5c51d645347bdf0001f1f280/Master/17719_MAIN%20%28bookmap%29_0000052086.xml/%24/_17719042_51082), [ZB5AZ101](https://www.se.com/uk/en/product/ZB5AZ101/single-contact-block-with-body-fixing-collar-plastic-screw-clamp-terminal1-no/), [ZB5AZ101 includes ZBE101](https://www.se.com/us/en/faqs/FA114806/).

The 12 A AC-3 rating is not a DC capacitive-load switching approval. Obtain applicable DC breaking/making and inrush guidance and determine whether a different pole arrangement or device is needed. The built-in NC mirror contact does not create monitored feedback by itself. Existing stop/restart limitations remain. The following A/B drawings retain the proposed topology for documentation and disconnected-driver evaluation only.

## PSU1 — Physical DC terminal allocation (agreed 2026-12-29)

Mean Well HDR-150-24 has one DC output, with duplicated positive and negative terminals. Pins 3 and 4 are common -V; pins 5 and 6 are common +V. The manufacturer [HDR-150-SPEC, 2025-12-12](https://www.mean-well.ru/uploads/files/datasheets/HDR-150-24.pdf) specifies these assignments and a combined 6.25 A / 150 W rating at 230 V AC, subject to derating. The following branch allocation is owner-approved; verify the actual unit markings before connection.

| PSU1 terminal | Polarity | Branch | Wire | Destination |
|---|---|---|---|---|
| 3 | -V (0 V) | A | W05 | DRV1 V- |
| 4 | -V (0 V) | B | W16 | K1 A2 |
| 5 | +V (24 V) | A | W01 | F1 input |
| 6 | +V (24 V) | B | W10 | F2 input |

Use separate conductors from the four physical DC terminals; no external jumper or distribution junction is needed at PSU1. These are separately fused branches, not galvanically isolated outputs. Do not join PSU1 to the independent Circuit C supply. During reviewed Korad-only dummy-load tests, physically disconnect PSU1 and use a suitable rated distribution junction for the single lab output. Do not parallel the two supplies. This allocation does not authorize energization.

## A — Motor power and protection

```text
             PSU1 — Mean Well HDR-150-24
               5 (+24 V)        3 (0 V)
                    |                 |
                [F1 3 A*]             |
                    |                 |
                [S1 ON/OFF]           |
                    |                 |
                [K1 Main NO]*          |
                    |                 |
             +------|-----------------|------+
             |      V+                V-     |
             |         DRV1 TB6600           |
             |      A+   A-   B+   B-        |
             +-------|----|----|----|--------+
                     |    |    |    |
                     |    |    |    |
                   black green red blue
             +-------|----|----|----|--------+
             |        M1 NEMA23              |
             +-------------------------------+
```

| Wire | From | To |
|---|---|---|
| W01 | PSU1:5 (+V) | F1 input |
| W02 | F1 output | S1 input |
| W03 | S1 output | K1 main input (1L1 candidate) |
| W04 | K1 main output (2T1 candidate) | DRV1 V+ |
| W05 | PSU1:3 (-V) | DRV1 V- |
| W06 | DRV1 A+ | M1 black |
| W07 | DRV1 A- | M1 green |
| W08 | DRV1 B+ | M1 red |
| W09 | DRV1 B- | M1 blue |

*Main pole shown conceptually; final DC configuration is pending qualification. K1 Main is mandatory in this proposed topology; do not bypass it. F1 protects the branch wiring, S1 provides routine manual switching, and K1 provides hardware-controlled power interruption. Both S1 and K1 Main must be closed for the driver to receive supply power. S1 is not a qualified safety isolator.

## B — Emergency stop and relay control

**Drawing labels:** S2 NC 11–12; S2 NO 23–24 (unused); S3 NO 3–4 (last verified allocation; see identity hold below); K1 AUX NO 13–14; K1 coil A1/A2.

```text
                    PSU1:6 (+24 V)
                           |
                       [F2 10 A*]
                           |
                  [S2 E-STOP 11-12 NC*]
                           |
                 +---------+---------+
                 |                   |
            [S3 RESET 3-4 NO]         [K1 13-14 NO]
                 |                   |
                 +---------+---------+
                           |
                           +----------------+
                           |                |
                          A1                |
                     [K1 Coil]       [D1 internal]
                       24 V DC              |
                          A2                |
                           |                |
                           +----------------+
                           |
                     PSU1:4 (0 V)
```

All solid lines represent electrical connections. K1 Main, K1 AUX, K1 Coil and D1 are parts of **one physical contactor**. D1 is shown functionally across the coil, not as external wiring. RESET is a momentary normally open pushbutton; K1 AUX is its normally open self-holding contact. S2 terminal markings reported 2026-12-29: 11–12 (expected NC) and 23–24 (expected NO). This conflicts with the earlier two-NC assumption; BC-P05-R1 subsequently reported PASS (2026-12-29); use 11–12 for Circuit B, with DC rating/positive-opening review still required. Leave 23–24 unwired; Circuit C NC monitoring allocation is blocked pending a suitable second NC contact or reviewed redesign. Do not join the independent Korad/PCB field supply to PSU1 through the E-stop contacts.

| Wire | From | To |
|---|---|---|
| W10 | PSU1:6 (+V) | F2 input |
| W11 | F2 output | S2:11 (NC) |
| W12 | S2:12 | S3:3 |
| W13 | S2:12 | K1:13 |
| W14 | S3:4 | K1:A1 |
| W15 | K1:14 | K1:A1 |
| W16 | K1 A2 | PSU1:4 (-V) |
| W17 | Retired | D1 integrated; no external wire |
| W18 | Retired | D1 integrated; no external wire |

*S2:11–12 contact type retest reported PASS; S2:23–24 (NO) remains disconnected.*

**Terminal identity hold (2026-12-29):** Latest operator message names S3 as 11–12 / 23–24, conflicting with earlier explicit S3 3–4 and S2 11–12 / 23–24 identification. The drawings retain the last functionally tested allocation pending confirmation of device identity. They are not instructions to rewire a changed component. If S3 has changed, verify its actual NO contact independently with all supplies isolated and update W12/W14 before further powered tests.

Verify all physical terminal labels, coil polarity and manufacturer installation instructions before assembly. W17/W18 are retained as retired identifiers for traceability. Do not add a separate suppressor to K1 without an engineering review.

## A+B — Combined reference

Both branches use one Mean Well DC output. Physical pairs 5/3 and 6/4 are internally common respectively at +V and -V; no external jumper needed.

```text
            Circuit A                     Circuit B
           PSU1:5 +24 V                  PSU1:6 +24 V
                | W01                         | W10
             F1 3 A*                    F2 10 A*
                | W02                         | W11
               S1                        S2 11-12 NC
                | W03                         |
           K1 1L1/2T1 NO*          +---------+---------+
                | W04              | W12               | W13
            DRV1 V+           S3 3-4 NO          K1 13-14 NO
          [TB6600 driver]          | W14               | W15
            DRV1 V-                +---------+---------+
                | W05                         |
                |                          K1 A1+
                |                         [24 V coil]
                |                          K1 A2-
                |                             | W16
           PSU1:3 -V                     PSU1:4 -V
```

D1 is integrated across K1 coil. All K1 contacts and the coil are one contactor. K1 main 1L1/2T1 is the candidate pole, not approved for motor load. S2 23–24 NO unused; S3 3–4 is last verified allocation, subject to identity hold.

### BC-A02 — A+B dummy-load test configuration (proposed, not authorized for energization)

```text
              Korad isolated DC output
                +24 V (0.200 A limit)
                         |
              rated distribution junction
                  +------+------+
                  |             |
                W01            W10
                  |             |
              F1 3 A*      F2 10 A*
                  |             |
                 S1       S2 11-12 NC
                  |             |
           K1 1L1/2T1 NO   +----+----+
                  |        |         |
                 W04     S3 NO     K1 AUX NO
                  |        |         |
             Rtest 47 kΩ    +----+----+
             >=0.25 W rated        |
                  |            A1+
                 W05        K1 coil
                  |            A2-
                  |             |
                  |            W16
                  +------+------+
                         |
               rated return junction
                         |
                      Korad -
```

This is the temporary test wiring only. Rtest candidate for initial voltage-only check: 47 kΩ ≥0.25 W with suitable working-voltage rating; approximately 0.511 mA and 0.0123 W at 24 V, combined nominal coil/load current about 110.5 mA. The previous 1 kΩ ≥2 W load remains a possible later resistive-load test. The 47 kΩ check does not establish reliable contact switching at rated load or driver inrush suitability. Confirm actual load, temperature/mounting, supply current limit and output-energy behavior, protection and DC control contact suitability before energizing. Disconnect both DC pairs from Mean Well and physically isolate all other supplies. TB6600, motor, interface PCB and USB remain disconnected. Resolve S2/S3/K1 identity discrepancies before power-on. Do not rely on F1/F2 to clear a current-limited fault. See verification plan for pre-power gate and test sequence.

## C — Embedded control and monitoring

**Status:** Schematic-derived connector allocation; physical board, harness and firmware reconciliation pending. No power-on or driver connection authorized. Source: active KiCad top-level `swexai_ctrl.kicad_sch` and connected `power.kicad_sch`, `mcu_interface.kicad_sch`, `motioncontrol.kicad_sch`, `inputs.kicad_sch`, `temperature.kicad_sch` at baseline commit `1c1abcb35532b6f7c719e6e6395de19e10588bfc` under [hardware/kicad/swexai_ctrl](../../../../hardware/kicad/swexai_ctrl). Pin assignments traced from schematic symbols and wires, not from historical backup sheets; actual PCB layout/assembly and connector orientation not independently checked. Wire identifiers below are proposed new harness identifiers, not evidence of installed wiring.

### C1 — Power and ground domains

```text
   PC USB -> NUCLEO-F446RE
                   |
          verified MCU power header
                   |
       J13:1  +3V3 | J13:2 +5V_CONTROL
       J13:3  GND_LOGIC
                   |
             SWEXAI-CTRL
      +------------+------------------+
      | Logic: MCU, U10, MAX31865     |
      | Separate isolated field I/O   |
      +------------+------------------+
                   |
          J_24V_INPUT1:1 +24V_IN
          J_24V_INPUT1:2 GND_FIELD
                   |
             independent Korad
                   24 V
```

PCB power sheet: J_24V_INPUT1 feeds PCB F1 (distinct from external F1), protection and U21; U21 generates +5V_FIELD referenced to GND_FIELD. Motion U10 and J12_1 positive terminals use +5V_CONTROL referenced to GND_LOGIC, **not +5V_FIELD**. J_5V_INPUT1 and J13:2/3 are connected to the same logic +5V_CONTROL/GND_LOGIC nets. Use one reviewed 5 V source path only; the proposed USB-powered NUCLEO-to-J13 path requires confirmation of the correct NUCLEO header, power configuration, direction, current budget and no backfeed. Leave J_5V_INPUT1 unwired under that option. No separate unreviewed 5 V feed. J13:1 receives 3.3 V from the reviewed MCU supply path. Do not equate carrier connector pin numbering with NUCLEO CN header pin numbering. No deliberate bridge between GND_LOGIC and GND_FIELD, or between independent Mean Well and Korad returns.

| Wire | From | To | Status |
|---|---|---|---|
| W20 | Independent Korad +24 V | J_24V_INPUT1:1 | Proposed |
| W21 | Independent Korad return | J_24V_INPUT1:2 | Proposed |
| W22 | NUCLEO CN6:4 (3.3 V) | J13:1 | MCU header/current budget pending |
| W23 | NUCLEO CN6:5 (5 V) | J13:2 | USB power configuration/current budget pending |
| W24 | NUCLEO CN6:6 (GND) | J13:3 | Operator-confirmed pin; continuity PASS reported |

The Korad must not simultaneously be the A+B test supply and an allegedly independent C field supply. For C-only testing physically isolate A+B. For later A+B+C operation the agreed arrangement uses Mean Well for A/B and Korad for C; no combined powered test authorized.

### C2 — Theta-axis stepper interface

U10 ULN2803A sinks the optocoupler input currents of the driver, with positive terminals connected to the logic 5 V rail. The exact TB6600 unit's input ratings, pulse timing, inversion, ENA semantics, backfeed behavior and USB/logic current budget are unqualified. Never treat ENA or X8 as a safety-rated disconnect.

| Wire | J12_1 pin | PCB net/function | U10 output | TB6600 signal | Future X8 |
|---|---:|---|---|---|---|
| W25 | 1 | +5V_CONTROL | — | PUL+ | X8:1 |
| W26 | 2 | STEP sink | 18 | PUL- | X8:2 |
| W27 | 3 | +5V_CONTROL | — | DIR+ | X8:3 |
| W28 | 4 | DIR sink | 17 | DIR- | X8:4 |
| W29 | 5 | +5V_CONTROL | — | ENA+ | X8:5 |
| W30 | 6 | ENA sink | 16 | ENA- | X8:6 |

Future cabinet X8 is optional for bench diagnostic routing and procurement remains deferred. Do not join the three pairs via an external jumper. J12_2 transfer axis is unused on standalone V1, all pins disconnected.

Carrier MCU interface J14:1 STEP, :2 DIR, :3 ENA (theta); :4 STEP, :5 DIR, :6 ENA (transfer). These correspond to schematic logic labels and U10 inputs 1–6. Actual NUCLEO GPIO/harness and firmware timer configuration are a separate verification activity; no assumption that old PA5/PB3 experiments establish the final mapping.

### C3 — Digital inputs and E-stop monitoring

Each connector J2–J9 has pin 1 field input and pin 2 GND_FIELD; each input uses the isolated PC817 circuit. Normal/active polarity at MCU must be verified, not inferred from old software labels.

| Connector | Pin 1 | Pin 2 | MCU interface |
|---|---|---|---|
| J2 | FIELD_ESTOP_SW | GND_FIELD | J15:1 LOGIC_ESTOP |
| J3 | FIELD_COVER_SW | GND_FIELD | J15:2 LOGIC_COVER_SW |
| J4 | FIELD_START_BTN | GND_FIELD | J15:3 LOGIC_START_BTN |
| J5 | FIELD_STOP_BTN | GND_FIELD | J15:4 LOGIC_STOP_BTN |
| J6 | FIELD_HOME_AXISA | GND_FIELD | J15:5 LOGIC_HOME_AXISA |
| J7 | FIELD_HOME_TRANSFER | GND_FIELD | J15:6 LOGIC_HOME_TRANSFER |
| J8 | FIELD_BATTER_LOW | GND_FIELD | J15:7 LOGIC_BATTER_LOW |
| J9 | FIELD_SPARE_DI | GND_FIELD | J15:8 LOGIC_SPARE_DI |

E-stop monitoring: use a separate suitably rated NC contact or a reviewed equivalent architecture supplying J2:1 from the protected C field supply in the healthy state; J2:2 is the field return. **Not yet wired.** Existing S2:11–12 is allocated to B, S2:23–24 is NO and remains unwired. Do not reuse the B contact or bridge separate supplies. Reserve W31/W32 for the future independent monitoring contact path; precise terminals and protected +24 V connection remain open. No bypass of FAULT_ESTOP. K1 auxiliary status alone would not prove S2 state.

J6 proximity sensor: candidate existing PNP NC 10–30 V sensor. Proposed W33 protected field +24 V to sensor supply, W34 GND_FIELD to sensor return, W35 sensor output to J6:1. J6:2 is the field return, not a sensor positive supply. Confirm actual sensor model, lead functions (do not guess from color), accessible rated protected +24 V tap, current and polarity before wiring. Leave sensor disconnected in C01.

### C4 — PT100 temperature interface

J18 schematic trace: :1 U11 FORCE+ (pin 8); :2 FORCE2 and RTDIN+ (pins 9/10); :3 RTDIN- and FORCE- (pins 11/12). Proposed 3-wire PT100 assignment W36/W37 to J18:1/:2 on the same RTD end and W38 to J18:3 opposite end, subject to physical sensor lead identification and MAX31865 three-wire topology/configuration review. No sensor lead color assumption or thermal qualification. J17 SPI/control harness: :1 TEMP_DRDY, :2 SPI1_MISO, :3 TEMP_CS, :4 SPI1_SCK, :5 SPI1_MOSI, :6 GND_LOGIC. Actual NUCLEO pin mapping and 3-wire acquisition verification pending. No heater connection. J10/J11 outputs remain disconnected in C01; detailed output use and load ratings are separate design work.

## A+B+C — System integration overview (not an installation drawing)

```text
 PSU1 Mean Well (one common output)
   5/3 -> F1 -> S1 -> K1 main -> DRV1 motor power -> M1
   6/4 -> F2 -> S2 NC -> S3 NO / K1 AUX -> K1 coil
                              |
             same physical K1, mechanical coupling

 PC USB -> NUCLEO -> SWEXAI-CTRL logic J13/J14/J15/J17
 Korad independent -> J_24V_INPUT1 field domain
 SWEXAI-CTRL J12_1 -> DRV1 STEP/DIR/ENA input pairs
 J2 <- independent E-stop NC monitoring path (unresolved)
 J6 <- proximity sensor (pending)
 J18 <- PT100 (pending)
```

A/B power interruption is independent of firmware; J2 is monitoring only. No joined independent supply returns assumed. This overview is the proposed integration configuration, not evidence of approved assembly. Current gate: C01 unpowered checks only; motor and heater power OFF. Existing terminal identity hold, F1/F2 qualification and DEV-001 remain applicable.

## Component baseline and qualification

| Ref | Item | Status / requirement |
|---|---|---|
| PSU1 | Mean Well HDR-150-24, nominal 24 V / 6.25 A | Existing; DC fault-current coordination required |
| F1 / FH1 | Motor fuse and holder | Actual F1 reported 3 A on 2026-12-30; F1 DC voltage rating, exact part and breaking capacity not separately confirmed. Prior 10 A / 32 V DC baseline superseded; 5 A candidate not selected. Verify actual holder and coordination before motor power. |
| S1 | Würth 471006268142 manual rocker | Existing; reported 28 V DC / 10 A resistive; verify capacitive inrush and DC switching |
| K1 | Schneider LC1D12BL, 24 V DC coil, 3 NO main, 1 NO + 1 NC aux | Purchased, operator-reported; qualify actual driver inrush, DC interruption, contact arrangement, contact failure and auxiliary rating |
| F2 / FH2 | Independent control fuse and holder | Actual F2 reported 10 A / 32 V DC on 2026-12-30, superseding 5 A / 32 V DC report; exact part, breaking capacity and holder unconfirmed. 1 A candidate remains provisional. 10 A is oversized for observed ~0.110 A coil current and cannot be assumed to protect the branch from a current-limited source. |
| S2 | CNAOM LA38; 11–12 NC and 23–24 NO (operator-reported retest PASS) | Existing; photo shows Ui 440 V, Ith 10 A, AC-15/DC-13, GB/T 14048.5; DC-13 Ie 5 A operator-reported, provisionally at 24 V; applicable voltage/source and positive-opening unverified; second NC monitoring path pending |
| S3 | Schneider ZB5AA3 + ZB5AZ101 (XB5AA31 equivalent), momentary 1 NO | Owned, operator-reported; verify assembly, contact and DC control-load rating |
| D1 | Integrated bidirectional diode suppression in LC1D12BL | No separate component purchase; verify actual coil release time and stopping behavior |
| DRV1 | TB6600 | Existing; driver input inrush and ENA polarity not fully qualified |
| M1 | STEPPERONLINE 23HS32-4004S NEMA23 | Existing bench motor only; not production motor selection |
| Wiring | Motor branch 1.5 mm²; control branch reported 1 mm (assumed 1.0 mm², previously proposed 0.75 mm²) | Confirm actual cross-section, conductor/insulation type and compatible terminations; motor size reported existing; protection review pending |

External bench references F1/D1 are local to this drawing and are not the identically named PCB-mounted devices. See [component inventory](electrical_components_and_purpose.md). Actual F1 3 A and F2 10 A / 32 V DC are operator-reported test hardware, not approved protection selections. Neither will clear a sustained fault limited to 0.200 A. F1 DC voltage rating not separately confirmed. Validate fuse time-current behavior and breaking rating against available fault current, conductor limits and driver inrush.

## Normal operating sequence

With S1 ON and all components functional: PSU on → K1 OFF; press RESET → K1 ON and driver supply available; release RESET → K1 held ON; press E-STOP → K1 drops; release E-STOP → K1 stays OFF if RESET is released; press RESET → supply available again. RESET is **not START**. Firmware must inhibit stale motion commands and require a separate deliberate motion command after reset/power restoration.

## Initial control tests (TB6600 disconnected)

| ID | Action | Expected / disposition |
|---|---|---|
| BC-B01 | Initial PSU power-up | K1 OFF |
| BC-B02 | Press RESET | K1 ON |
| BC-B03 | Release RESET | K1 remains ON |
| BC-B04 | Press E-STOP | K1 OFF |
| BC-B05 | Release E-STOP with RESET released | K1 remains OFF |
| BC-B06 | Press RESET with E-STOP engaged | K1 remains OFF |
| BC-B07 | Remove/restore supply with RESET released | K1 remains OFF |
| BC-B08 | Simulate open E-stop wiring with power safely isolated before rewiring | K1 cannot energize |
| BC-B09 | Remove F2 with supply isolated, then test | K1 cannot energize |
| BC-B10 | Hold RESET while releasing E-STOP | Known design limitation: K1 can re-energize; fails monitored-reset objective |
| BC-B11 | Cycle S1 while K1 held | Known limitation: driver supply can return without RESET; assess restart hazard |

BC-B01…B09 are operator-reported PASS for preliminary coil-only functional checks, including pre-existing open-circuit checks and restoration (2026-12-29). BC-B10 operator explicitly confirms K1 energizes on E-stop release while RESET is held; monitored-reset objective FAIL (RST-01 open; production redesign deferred under DEV-001); BC-B11 included in the reported A+B aggregate test pass; exact voltage/K1 state not separately confirmed, diagnostic only; restart limitation remains open. See the [verification report](../verification/rev0.1/SWEXAI_HW_VVR_001_v0.1.md). No loaded or safety validation is implied. For the initial coil-only test, use an isolated Korad 24 V / 0.200 A arrangement only after protection and contact-rating review; see verification plan. F2 10 A is not a qualified permanent control fuse, nor effective fault-clearing protection at a 0.200 A current limit. Verify contacts using appropriate isolated continuity measurements or safe voltage measurements; do not use resistance mode on energized wiring.

## Safety holds and limitations

- Single-channel ordinary relay circuit is a provisional bench concept, not a validated safety function. A welded main contact can defeat interruption.
- No monitored reset, no welded-contact detection; held/stuck RESET can re-energize K1 after E-stop release or power restoration.
- S1 does not drop K1 in this topology. Stored driver energy and motor inertia mean power removal is not necessarily immediate motion stop.
- Separate PCB/logic supplies can remain live after motor power interruption. No backfeed or unintended movement may occur.
- Before any powered motor test: resolve the above hazards for the bench risk assessment, qualify the actual DC switching/protection components, validate independent stop and restart behavior, guard moving parts, and satisfy the existing [verification plan](../verification/rev0.1/SWEXAI_HW_VTP_001_v0.1.md). Keep TB6600 motor power OFF until these gates are met. Mains/heating wiring is outside this document.
- Circuit C pin allocation documented; physical wiring and independent J2 monitoring remain pending. J2 monitoring is not a hardware power interruption.

**Release disposition: NOT APPROVED.** This reference replaces inconsistent conceptual A/B drawings for the bench, without claiming physical implementation or safety validation.

## Development scope decision — DEV-001 (2026-12-29)

See [ADR-007](adr/ADR-007.md#dev-001--stage-limited-deferral-of-rst-01-implementation-2026-12-29). Production monitored-reset implementation deferred, not waived. Continue unpowered Circuit A work and reviewed isolated harmless-load checks without TB6600. Motor power holds unchanged pending actual bench risk review and pre-power qualification; only a guarded uncoupled motor may be considered under a separately reviewed development deviation. No coupled machine or production release on this basis.

## A+B verification result and actual fuse ratings (2026-12-30)

BC-A02.1…A02.8 operator-reported PASS (aggregate) with shared Korad and planned 47 kΩ dummy load. BC-B11 diagnostic interpreted provisionally as matching predicted S1-cycle behavior, not safety acceptance. Actual F1 3 A and F2 10 A / 32 V DC reported; asterisks on fuse ratings denote unqualified bench hardware. Exact current/mode, voltage readings, F1 DC rating, actual load/isolated setup and terminal identity review not separately confirmed. Both fuses oversized relative to proposed 0.200 A lab current limit. F2 10 A is unsuitable to assume effective control-branch protection on a 6.25 A nominal supply; review appropriate smaller DC-rated protection and source coordination. Next: Circuit C documentation and unpowered checks; powered integration and motion remain blocked pending existing gates. See verification report.

### C01 physical connector identification hold (2026-12-30)

Operator reports that J2 and J6 are absent on the physical PCB. Active `hardware/kicad/swexai_ctrl/swexai_ctrl.kicad_pcb` at commit `7aeaedcb059ea2a2bfa0cd756464b173857c6447` contains both footprints (2-position, 5 mm pitch). J2 pad 1 FIELD_ESTOP_SW, pad 2 GND_FIELD; J6 pad 1 FIELD_HOME_AXISA, pad 2 GND_FIELD. In front-view KiCad coordinates (x right, y down), J2 pad 1 at (85.2, 93.7375) mm is the top connector of the J2–J5 vertical group; J6 pad 1 at (148.75, 79.8525) mm is the top connector of the J6–J9 group, to its right and higher. Both pad 2 positions are 5 mm right of pad 1. This describes the repository layout only; physical PCB revision, assembly population and markings not verified. Do not assign arbitrary terminals based on position alone. The discrepancy may be missing labels, unpopulated terminals or a different manufactured revision. BC-C01.1/.2 remain pending until identification; continue C01.3–.8 only where pin identities are confirmed and all supplies/harnesses disconnected. Optional separate field ground check from J_24V_INPUT1:2 to an accessible, positively identified U21:2 (schematic and layout both GND_FIELD) does not replace J2/J6 branch checks. Do not probe a regulator of uncertain identity/pinout. Obtain PCB photo or exact manufactured layout/revision to reconcile; no rewiring or energization on this basis.

**Identification update (2026-12-30):** Operator confirms both J2 and J6 are present. The reported absence is resolved; retain earlier entry as history. Original C01.1–.8 sequence reinstated on positively identified pins with all supplies and external harnesses disconnected. Physical pin orientation and continuity results not yet reported; no electrical test pass or power-on authorization.

### C02 — proposed USB-powered logic supply mapping (2026-12-30)

BC-C01.1–.8 aggregate PASS reported. [ST UM1724 Rev 17](https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf) sections 7.5.1/7.5.4 and Table 29 (pp. 21, 23, 59) identify NUCLEO-F446RE MB1136 CN7:16 (+3.3 V), :18 (+5 V), :20 (GND). Proposed harness W22 CN7:16 -> J13:1; W23 CN7:18 -> J13:2; W24 CN7:20 -> J13:3. Confirm board variant, orientation and actual jumper settings. With USB power, JP5 1–2 and JP1 configuration determine available total current (300 mA max with JP1 open, 100 mA max with JP1 fitted); these are combined board/extension budgets, not spare output current. No second feed to J_5V_INPUT1. C02A verifies the standalone NUCLEO source only. Carrier remains disconnected; connection pending C02B power-budget, short-circuit and harness review. No PCB/firmware changes.

**Owner-approved power selection (2026-12-30):** [ADR-009](adr/ADR-009.md) accepts J13 as normal logic power path, with J_5V_INPUT1 disconnected. Alternative input allowed only under a separately reviewed isolated-source configuration. No PCB rework; no carrier power-on until C02B prerequisites are satisfied.

### C02 CN6 harness allocation — operator update (2026-12-30)

Operator reports BC-C02A PASS as expected and using CN6 rather than CN7 to power carrier. [ST UM1724 Rev 17](https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf) Table 19 (p.48), §7.5.4 (p.23) confirms CN6:4 +3.3 V, :5 +5 V, :6/:7 GND. Adopt CN6 as current harness reference; earlier CN7 option is electrically equivalent but not the reported connector in use. W22 CN6:4 -> J13:1; W23 CN6:5 -> J13:2; W24 CN6:6 (or :7, record actual) -> J13:3. Actual end-to-end pin allocation not yet measured. J_5V_INPUT1 remains disconnected under ADR-009. Standalone rail results aggregate PASS; exact voltages and JP1/JP5 actual settings not separately provided. USB current ceiling remains 100/300 mA according to JP1, including board and extensions; 3.3 V regulator U4 500 mA maximum also subject to upstream budget. C02B unpowered harness and rail resistance review next. No carrier energization approval.

**CN6 configuration confirmation (2026-12-31):** W22 CN6:4 -> J13:1 (+3.3 V); W23 CN6:5 -> J13:2 (+5 V); W24 CN6:6 -> J13:3 (GND). Operator confirms actual ground pin 6 and J_5V_INPUT1 disconnected. Previous JP1 open and JP5 USB mode reports assumed unchanged. BC-C02B.1–.8 preliminary PASS reported; no carrier power authorization pending current-budget, sequencing/backfeed and protection review. No hardware design change.
