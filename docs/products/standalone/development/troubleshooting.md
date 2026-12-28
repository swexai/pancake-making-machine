# Troubleshooting — development investigations

**Status:** Working index; evidence remains in [verification records](../verification/rev0.1/README.md).

| Issue | Investigation / disposition |
|---|---|
| Zero/unexpected voltage reading | Confirm meter mode, reference domain and supply; never measure resistance live; distinguish PWM average from waveform |
| STEP PWM / TIM4 | GitHub versus local timer configuration discrepancy; waveform/frequency/duty verification pending; do not infer waveform from DC reading |
| ULN2803 / TB6600 | Open-collector sinking and optocoupler input current/ENA polarity need loaded verification |
| U21 converter | BOM TRACO vs reported RECOM; inspect physical marking; input transient protection pending |
| Output resistors | 470 Ω vs 1 kΩ historical records; reconcile actual assembly |
| E-stop active | FAULT_ESTOP recorded; do not bypass; verify J2 powered transfer and independent hardware stopping |
| Fuse coordination | 10 A installed vs 5 A candidate; current-limited PSU may not clear fuse; qualify |

For each new issue record date, configuration, symptom, expected, hypothesis, method, result, root cause or unresolved status, and corrective action. No unrecorded test is promoted to PASS.
