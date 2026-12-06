# Bench testing and validation

Record test results with firmware commit, board revision, receiver model and test setup. Never mark a feature as supported based only on a successful compile.

## PWM input test record

| Field | Value |
|---|---|
| Firmware commit | |
| MCU / board | STM32F401CCU6 Black Pill |
| Receiver | |
| Receiver firmware | |
| Input pin | PB15 / PB14 |
| Signal voltage | |
| Common ground verified | |
| Pulse range measured | |
| Refresh rate measured | |
| Startup order | |
| Cold-start repetitions | |
| Signal-loss response | |
| Result / notes | |

## CRSF test record

| Field | Value |
|---|---|
| Firmware commit | |
| Receiver | |
| Receiver firmware | |
| UART instance and pins | |
| Signal voltage / inversion | |
| Baud rate | |
| Valid frame reception | |
| CRC validation | |
| Channel decoding | |
| Link-loss response | |
| Result / notes | |

## Minimum validation checklist

- [ ] Verify wiring and voltage before connecting the MCU.
- [ ] Confirm timer/UART clock configuration.
- [ ] Test receiver powered before MCU.
- [ ] Test MCU powered before receiver.
- [ ] Test simultaneous power-up.
- [ ] Repeat cold starts.
- [ ] Test neutral, minimum and maximum channel positions.
- [ ] Disconnect receiver signal and verify safe behaviour.
- [ ] Confirm LED outputs do not activate unexpectedly during startup.
- [ ] Record raw measurements and firmware commit.
