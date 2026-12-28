# Common platform interface principles

**Status:** Draft direction

Separate machine application, motion, thermal, sensing, diagnostics and hardware abstraction. STEP/DIR/ENA and temperature measurement are candidates for shared contracts; exact electrical characteristics and safe states are product/configuration-specific. Deployment configuration determines one station, sequential transfer or parallel stations; reuse must not bypass product safety. See [standalone interface register](../products/standalone/interfaces.md). Promote interfaces here only after responsibilities, versioning and verification are established.
