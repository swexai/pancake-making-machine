# Motion control

A two-phase stepper uses energized windings to produce torque. Use unpowered resistance measurements to identify coil pairs, not cross-phase leads; never disconnect windings under power. STEP commands increments; DIR selects direction; ENA semantics depend on driver. Microstepping subdivides a full step; it does not guarantee positioning accuracy or proportional torque.

Holding torque differs from speed-dependent running torque. Sizing needs inertia, acceleration, friction, hose loads, speed–torque curve, duty and margin. NEMA frame size is mounting geometry, not torque specification. See [motor analysis](../platform/motion/motor_selection_standalone_vs_industrial.md).
