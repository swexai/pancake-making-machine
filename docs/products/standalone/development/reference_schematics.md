# SWEXAI — Bench Commissioning Reference Schematics

**Document:** SWEXAI-BC V0.19 | **Date:** 2026-12-30  
**Scope:** Current standalone V1 development bench, NEMA23/TB6600 only.  
**Status:** Reference topology established; hardware qualification pending. **NOT APPROVED for powered motor commissioning or production use.**

This is the single reference for external bench wiring. Circuit A and Circuit B use the same PSU1 and the same physical K1. Circuit C (STM32/interface PCB/driver signals and E-stop monitoring) will be documented separately. The agreed bench routing concept adds six internal X8 signal disconnect terminals; see [bench setup Rev 0.4](bench_setup.md#x8--internal-signal-disconnecttest-interface). X8 is not a safety disconnect and does not change A/B. No PCB layout or firmware change is implied.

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
- Circuit C is pending; J2 E-stop monitoring is not itself a hardware power interruption.

**Release disposition: NOT APPROVED.** This reference replaces inconsistent conceptual A/B drawings for the bench, without claiming physical implementation or safety validation.

## Development scope decision — DEV-001 (2026-12-29)

See [ADR-007](adr/ADR-007.md#dev-001--stage-limited-deferral-of-rst-01-implementation-2026-12-29). Production monitored-reset implementation deferred, not waived. Continue unpowered Circuit A work and reviewed isolated harmless-load checks without TB6600. Motor power holds unchanged pending actual bench risk review and pre-power qualification; only a guarded uncoupled motor may be considered under a separately reviewed development deviation. No coupled machine or production release on this basis.

## A+B verification result and actual fuse ratings (2026-12-30)

BC-A02.1…A02.8 operator-reported PASS (aggregate) with shared Korad and planned 47 kΩ dummy load. BC-B11 diagnostic interpreted provisionally as matching predicted S1-cycle behavior, not safety acceptance. Actual F1 3 A and F2 10 A / 32 V DC reported; asterisks on fuse ratings denote unqualified bench hardware. Exact current/mode, voltage readings, F1 DC rating, actual load/isolated setup and terminal identity review not separately confirmed. Both fuses oversized relative to proposed 0.200 A lab current limit. F2 10 A is unsuitable to assume effective control-branch protection on a 6.25 A nominal supply; review appropriate smaller DC-rated protection and source coordination. Next: Circuit C documentation and unpowered checks; powered integration and motion remain blocked pending existing gates. See verification report.
