# SWEXAI-CTRL Rev 0.1 — PCB verification
Initial electrical commissioning records dated 2026-12-11, with follow-up tests recorded on 2026-12-12. **Overall release: NOT APPROVED.**

- [Verification Test Plan (VTP-001 v0.1)](SWEXAI_HW_VTP_001_v0.1.md)
- [Verification Test Log (VTL-001 v0.1, CSV)](SWEXAI_HW_VTL_001_v0.1.csv)
- [Verification & Validation Report (VVR-001 v0.1)](SWEXAI_HW_VVR_001_v0.1.md)

These GitHub-native **Markdown and CSV transcriptions** are intended for versioned review and audit. The original PDF and Excel binary artifacts generated during commissioning are **not yet uploaded here**. CSV is a portable representation of test rows, not a replacement for the Excel workbook with its dashboard, formulas, and defects sheets.

Outstanding: full input-protection qualification, actual schematic/BOM traceability, isolation review, STM32 integration, I/O, motion, temperature, E-stop, and complete machine validation.

2026-12-12: Added field/logic continuity, logic rail checks, standalone NUCLEO 3.3/5 V and jumper confirmation, unpowered ULN2803/Axis-A interface wiring, TB6600 identification/settings, and NEMA 23 resistance measurements. Powered driver input and motor rotation tests remain pending.

2026-12-20 update: Added MAX31865 SPI bench verification (U11 VDD 3.29 V; CS idle 3.29 V; PA4/PA5/PA6/PA7 continuity PASS; SPI Mode 1, prescaler 256; `RTDTEST initial=0x00 test=0x10 restored=0x00; PASS`). Added historical failed attempts, pending PT100 real measurements, operator-reported E-stop receipt without safety commissioning, and TIM4 PWM status requiring GitHub source/waveform verification. Overall **NOT APPROVED**; simulation temperatures are not physical measurements.
