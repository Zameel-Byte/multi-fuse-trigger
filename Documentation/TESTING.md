# Multi Fuse bench testing and validation

Record each result with the firmware commit, board revision, confirmed MCU marking, receiver model and test setup. No test result should be treated as validated until measurements and pass/fail criteria are recorded; a successful compile is not hardware validation.

When sharing results publicly, use the [Hardware validation report issue form](https://github.com/Zameel-Byte/multi-fuse-trigger/issues/new?template=hardware_validation.yml) so that board, receiver, power sequence and measurements are recorded consistently.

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

## ER4 PWM power-sequence observation

Initial bench observations reported with the RadioMaster ER4 ELRS receiver:

- Receiver powered before the STM32: channel outputs respond as expected.
- STM32 powered before the receiver, with PWM and ground still connected while receiver power is cycled: USB diagnostics continue, but the reported readings remain at zero and `SAFETY:0`.
- On a later receiver power cycle, valid inputs were observed: trigger `989 us`, mode `1500 us` or `2012 us`, both channels at `V:1 F:20`, and `SAFETY:2`. This confirms input capture recovered, but does not by itself confirm output activation.
- Time waited for recovery, MCU board revision, receiver supply voltage and PWM update rate were not recorded. Repeat the test while capturing these details before considering startup recovery validated.

`SAFETY:0` means waiting for receiver signals, `SAFETY:1` means validating stable signals, and `SAFETY:2` means active. These states are not CPU fault codes. In the observations above, continuing USB output indicates that the firmware loop was still running.

The `989 us` trigger value is a valid low position. It will not activate an output: CH2 must rise above `1800 us`, and CH3 selects whether one, two or three successive outputs are activated. Verify the trigger value crosses that threshold after `SAFETY:2` before concluding the outputs have failed.

The firmware requires 20 valid frames per input and then 500 ms of stable signal before becoming active. At a 50 Hz frame rate, this is about 0.9 seconds after valid pulses begin; allow at least 2 seconds when repeating the test and record the actual receiver update rate.

PB14 (mode) and PB15 (trigger) use internal pull-downs in both the CubeMX configuration and firmware GPIO initialization. This keeps the inputs at a defined low level when the receiver is unpowered or disconnected. Verify the signal voltage is safe for the STM32 before connecting the receiver.

The free GitHub Actions workflow runs host-side PWM startup, invalid-pulse, timeout and recovery tests, and checks that the CubeMX and firmware GPIO pull configurations stay aligned. USB diagnostics also report cumulative serviced rising/falling EXTI counts for CH2 and CH3 since boot. Zero counts indicate the MCU has not observed transitions on that input; nonzero counts with invalid/zero pulse readings mean edges are arriving but valid pulse widths are not being decoded. These automated checks do not replace the ER4 power-sequence bench test.

For the next ER4 or ER5A V2 run, record USB status continuously from before receiver power-up, note the CH2/CH3 edge counts and pulse readings during startup and after receiver power-cycle, measure both PWM pins during the failed startup, then move CH2 from below `1200 us` to above `1800 us` while the status reports `SAFETY:2`.

## ER5A V2 PWM compatibility (pending)

The ER5A V2 is the current validation target. RadioMaster lists it as an ELRS PWM receiver. With PWM outputs selected, it uses the same type of receiver-to-controller signal that the firmware captures; CRSF support is not required for this wiring. This is interface-level expectation only, not a compatibility test. Before connecting it, verify its channel-to-output mapping, signal voltage, refresh rate and failsafe behavior. Then repeat the PWM startup and channel-output tests above and record the ER5A V2 firmware version and results. ER5C V2 remains a separate, untested variant.

## ELRS PWM receiver emulator

The host test suite emulates receiver output at the PWM input callback. It covers:

- No PWM pulses before transmitter connection, followed by link startup and input recovery.
- Receiver power cycling and recovery after the 100 ms input timeout.
- ELRS PWM frame rates from 50 Hz through 400 Hz, using normal (988–2012 us) and extended (885–2115 us) servo pulse ranges.
- Configured failsafe PWM values (CH2 1500 us and CH3 988 us in the emulator).
- Serial-like short transitions and half-width pulses below the firmware's 800 us minimum; neither should validate as servo PWM.

ExpressLRS can also select serial output (such as CRSF or SBUS) in its Lua/WebUI configuration; that output is not decoded by this PWM firmware. Do not route serial output to PB14/PB15 and expect PWM capture. Select servo-style PWM, map receiver CH2/CH3 to PB15/PB14, and set a safe CH2 failsafe value. The firmware accepts the documented normal and extended servo ranges; half-width pulses are not fully supported, and duty-cycle, binary and DShot modes are not servo PWM. See the [ExpressLRS PWM receiver documentation](https://www.expresslrs.org/hardware/pwm-receivers/#serial-output).

These are software-emulated signal tests, not tests of an ER4/ER5A RF link, electrical voltage, MCU EXTI hardware, physical power sequencing or channel outputs. The serial test uses short transitions, not actual CRSF/SBUS frames or their interrupt load. A real receiver-and-board bench test is still required.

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
