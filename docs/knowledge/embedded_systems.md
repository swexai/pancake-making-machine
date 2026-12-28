# Embedded systems

GPIO controls or reads discrete electrical states. PWM duty = high time / period; frequency = 1 / period. Hardware timers can generate pulses without software bit-banging. Configure actual timer clock, prescaler, auto-reload, channel, alternate function and output enable. A DC meter reading cannot validate pulse width or frequency.

SPI transfers clocked serial data; mode sets clock polarity/phase and chip-select frames transactions. MAX31865 converts RTD resistance to digital readings. A register write/read/restore test is useful but does not establish temperature accuracy. See [verification](../products/standalone/verification/README.md); actual TIM4 configuration discrepancy remains open.
