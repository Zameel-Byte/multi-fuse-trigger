# Multi Fuse bench testing and validation

Record each result with the firmware commit, board revision, confirmed MCU marking, receiver model and test setup. No test result should be treated as validated until measurements and pass/fail criteria are recorded; a successful compile is not hardware validation.

## PWM input test record

| Field | Value |
|---|---|
| Firmware commit | |
| MCU / board | STM32F411CCU6 Black Pill |
| Receiver | |
| Receiver firmware | |
| Input pins | PB15 (receiver CH2 trigger) / PB14 (receiver CH3 mode) |
| Signal voltage | |
| Common ground verified | |
| Pulse range measured | |
| Refresh rate measured | |
| Startup order | |
| Cold-start repetitions | |
| Signal-loss response | |
| Result / notes | |

## Channel-output test record

| Field | Value |
|---|---|
| Firmware commit | |
| Board revision and MCU marking | |
| Output driver / load | |
| Supply voltage and current limit | |
| Channels tested | |
| Startup output state | |
| Trigger and mode response | |
| Signal-loss output state | |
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
- [ ] Confirm all channel outputs remain inactive during startup and signal loss.
- [ ] Verify output-driver and load current limits independently of the MCU GPIO limits.
- [ ] Record raw measurements and firmware commit.
