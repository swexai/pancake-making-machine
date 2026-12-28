# Testing and debugging

Start with known safe state, expected behavior and one controlled change. Record configuration, instrument/range, reference points, expected and actual, result and unresolved questions. Continuity does not prove load performance or safety. A passed SPI register test does not prove sensor calibration. A DC meter does not substitute for a scope when waveform evidence is required.

Unit tests exercise isolated logic; integration tests interfaces; regression tests detect unintended changes. Distinguish simulated and real hardware evidence. See [verification](../products/standalone/verification/README.md) and [troubleshooting](../products/standalone/development/troubleshooting.md).
