# Relays and switching

AC at 50 Hz crosses current zero twice per cycle, helping arcs extinguish; DC lacks this natural crossing. A 250 VAC rating is not proof of 24 VDC breaking capacity. Check voltage, current, load type and inrush.

NO = normally open; NC = normally closed, referenced to unactuated state. Relay coil moves internal armature, actuating main and auxiliary contacts; not an external mechanical linkage. RESET NO briefly energizes coil; AUX NO in parallel holds it after release. Opening NC stop drops coil. Suppression limits inductive turn-off transients but may delay release.

Example: bench K1 is one physical device. Ordinary self-hold is not a validated safety function: welded contact, stuck RESET and automatic re-energization must be assessed. See [A/B reference](../products/standalone/development/reference_schematics.md).
