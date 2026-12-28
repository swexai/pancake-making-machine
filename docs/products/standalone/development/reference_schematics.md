# SWEXAI — Bench Commissioning Reference Schematics

**Document:** SWEXAI-BC V0.1 | **Date:** 2026-12-27  
**Scope:** Current standalone V1 development bench, NEMA23/TB6600 only.  
**Status:** Reference topology established; hardware qualification pending. **NOT APPROVED for powered motor commissioning or production use.**

This is the single reference for external bench wiring. Circuit A and Circuit B use the same PSU1 and the same physical K1. Circuit C (STM32/interface PCB/driver signals and E-stop monitoring) will be documented separately. The agreed bench routing concept adds six internal X8 signal disconnect terminals; see [bench setup Rev 0.3](bench_setup.md#x8--internal-signal-disconnecttest-interface). X8 is not a safety disconnect and does not change A/B. No PCB layout or firmware change is implied.

## A — Motor power and protection

```text
             PSU1 — Mean Well HDR-150-24
                +V (+24 V)       -V (0 V)
                    |                 |
                [F1 fuse]             |
                    |                 |
                [S1 ON/OFF]           |
                    |                 |
                [K1 Main NO]          |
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
| W01 | PSU1 +V | F1 input |
| W02 | F1 output | S1 input |
| W03 | S1 output | K1 Main COM/input |
| W04 | K1 Main NO/output | DRV1 V+ |
| W05 | PSU1 -V | DRV1 V- |
| W06 | DRV1 A+ | M1 black |
| W07 | DRV1 A- | M1 green |
| W08 | DRV1 B+ | M1 red |
| W09 | DRV1 B- | M1 blue |

K1 Main is mandatory in this proposed topology; do not bypass it. F1 protects the branch wiring, S1 provides routine manual switching, and K1 provides hardware-controlled power interruption. Both S1 and K1 Main must be closed for the driver to receive supply power. S1 is not a qualified safety isolator.

## B — Emergency stop and relay control

```text
                    PSU1 +V (+24 V)
                           |
                       [F2 fuse]
                           |
                     [S2 E-STOP NC]
                           |
                 +---------+---------+
                 |                   |
            [S3 RESET NO]       [K1 AUX NO]
                 |                   |
                 +---------+---------+
                           |
                           +----------------+
                           |                |
                          A1                |
                     [K1 Coil]       [D1 suppressor]
                       24 V DC              |
                          A2                |
                           |                |
                           +----------------+
                           |
                     PSU1 -V (0 V)
```

All solid lines represent electrical connections. K1 Main, K1 AUX and K1 Coil are parts of **one physical relay**. RESET is a momentary normally open pushbutton; K1 AUX is its normally open self-holding contact. S2 uses one normally closed contact; the second NC contact of the reported LA38 is allocated to Circuit C monitoring, pending separate verification. Do not join the independent Korad/PCB field supply to PSU1 through the E-stop contacts.

| Wire | From | To |
|---|---|---|
| W10 | PSU1 +V | F2 input |
| W11 | F2 output | S2 NC input |
| W12 | S2 NC output | S3 NO input |
| W13 | S2 NC output | K1 AUX NO input |
| W14 | S3 NO output | K1 A1 |
| W15 | K1 AUX NO output | K1 A1 |
| W16 | K1 A2 | PSU1 -V |
| W17 | K1 A1 | D1 terminal 1 |
| W18 | K1 A2 | D1 terminal 2 |

Terminal numbers and D1 polarity depend on the selected relay and suppressor. Confirm manufacturer wiring before assembly.

## A+B — Combined reference

```text
                         PSU1 +V
                            |
               +------------+------------+
               |                         |
          A: MOTOR POWER          B: RELAY CONTROL
               |                         |
              F1                        F2
               |                         |
              S1                    S2 E-STOP NC
               |                         |
          K1 Main NO             +-------+-------+
               |                 |               |
               |             S3 RESET NO    K1 AUX NO
               |                 |               |
               |                 +-------+-------+
               |                         |
               |                         +-------+
               |                         |       |
           TB6600 V+                  K1 Coil   D1
           TB6600 V-                     |       |
               |                         +-------+
               |                         |
               +------------+------------+
                            |
                         PSU1 -V
```

## Component baseline and qualification

| Ref | Item | Status / requirement |
|---|---|---|
| PSU1 | Mean Well HDR-150-24, nominal 24 V / 6.25 A | Existing; DC fault-current coordination required |
| F1 / FH1 | Motor fuse and holder | Existing reported 10 A / 32 V DC Littelfuse 0287010.PXCN and 0FHA0002ZXJ holder; 5 A DC fuse is a **provisional candidate**, not an approved replacement |
| S1 | Würth 471006268142 manual rocker | Existing; reported 28 V DC / 10 A resistive; verify capacitive inrush and DC switching |
| K1 | 24 V DC coil, one NO power contact and one NO holding contact | No approved model; qualify actual driver inrush, DC interruption, contact failure and auxiliary rating |
| F2 / FH2 | Independent control fuse and holder | 1 A DC-rated provisional candidate; select using coil current, wire rating and PSU fault response |
| S2 | CNAOM LA38, reported two NC contacts | Existing; verify positive-opening contact and DC control-load rating |
| S3 | Momentary 1 NO reset button | Schneider XB5AA31 candidate; purchase not confirmed |
| D1 | Relay coil suppression | TBD; match coil, polarity and release time |
| DRV1 | TB6600 | Existing; driver input inrush and ENA polarity not fully qualified |
| M1 | STEPPERONLINE 23HS32-4004S NEMA23 | Existing bench motor only; not production motor selection |
| Wiring | Motor branch 1.5 mm²; control branch 0.75 mm² copper | Motor size reported existing; control size proposed; validate both and terminations |

External bench references F1/D1 are local to this drawing and are not the identically named PCB-mounted devices. See [component inventory](electrical_components_and_purpose.md). The existing 10 A fuse must not be represented as an approved 5 A installation; neither rating is qualified for the current-limited PSU. Validate fuse time-current behavior and breaking rating against available fault current, conductor limits and driver inrush.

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

All tests are **planned**, not recorded as passed. Verify contacts using appropriate isolated continuity measurements or safe voltage measurements; do not use resistance mode on energized wiring.

## Safety holds and limitations

- Single-channel ordinary relay circuit is a provisional bench concept, not a validated safety function. A welded main contact can defeat interruption.
- No monitored reset, no welded-contact detection; held/stuck RESET can re-energize K1 after E-stop release or power restoration.
- S1 does not drop K1 in this topology. Stored driver energy and motor inertia mean power removal is not necessarily immediate motion stop.
- Separate PCB/logic supplies can remain live after motor power interruption. No backfeed or unintended movement may occur.
- Before any powered motor test: resolve the above hazards for the bench risk assessment, qualify the actual DC switching/protection components, validate independent stop and restart behavior, guard moving parts, and satisfy the existing [verification plan](../verification/rev0.1/SWEXAI_HW_VTP_001_v0.1.md). Keep TB6600 motor power OFF until these gates are met. Mains/heating wiring is outside this document.
- Circuit C is pending; J2 E-stop monitoring is not itself a hardware power interruption.

**Release disposition: NOT APPROVED.** This reference replaces inconsistent conceptual A/B drawings for the bench, without claiming physical implementation or safety validation.
