# Multi Fuse

Multi Fuse is an open-source, receiver-controlled, ten-channel output controller. The current firmware project targets an STM32F411CCU6 Black Pill and uses two PWM receiver channels to control ten switched outputs.

> **Status:** Early development. Firmware is present, but receiver compatibility, output wiring and safety behaviour still require documented bench validation. Planned features are identified below.

**Built openly. Improved together.**

## Current hardware target

| Function | Assignment |
|---|---|
| MCU | STM32F411CCU6 |
| Development board | STM32 Black Pill |
| Firmware project | STM32CubeIDE (`Multi_Fuse`) |
| Trigger input | PB15 — receiver CH2 PWM |
| Mode input | PB14 — receiver CH3 PWM |
| Status LED | PC13 — active LOW |
| Channel outputs | CH1–CH10; GPIO mapping below |
| Receiver validation | RadioMaster ER4 / ER5 not yet documented as validated |
| Additional input protocol | CRSF — planned |

| Output channel | MCU pin | Output channel | MCU pin |
|---|---|---|---|
| CH1 | PB3 | CH6 | PA7 |
| CH2 | PB8 | CH7 | PB1 |
| CH3 | PB5 | CH8 | PA6 |
| CH4 | PB6 | CH9 | PB10 |
| CH5 | PB7 | CH10 | PB12 |

The GPIO pins are control signals for the external output-driver circuitry; do not connect loads directly unless their electrical requirements are within the MCU pin ratings. Verify every pin against the exact board revision before wiring.

## Firmware behaviour

- The firmware reads receiver CH2 as the trigger and CH3 as the mode input.
- It waits for both PWM inputs to become valid and remain stable before enabling the application logic.
- CH2 must rise above 1800 us to trigger an output; CH3 selects how many successive channels are activated: one, two or three.
- Loss of valid receiver input returns the firmware to its safe state and clears the channel outputs.
- USB CDC diagnostics report PWM status and the current safety state.

These are behaviours present in the source; they are not a claim that the system has passed hardware validation.

## Feature status

| Feature | Status |
|---|---|
| STM32F411CCU6 firmware target | Configured |
| Ten channel GPIO outputs | Implemented; electrical validation pending |
| PWM trigger and mode input | Implemented; receiver validation pending |
| Startup gating and signal timeout | Implemented; bench validation pending |
| USB CDC diagnostics | Implemented; validation pending |
| RadioMaster ER4 PWM | Works receiver-first; MCU-first startup/power-cycle recovery issue remains under investigation |
| RadioMaster ER5 compatibility | Not yet tested |
| CRSF input | Planned |
| Configurable channel mapping | Planned |
| Firmware update / bootloader | Planned |

A feature is not considered **supported** until implementation limits, hardware requirements and test results are documented.

## Repository layout

```text
Firmware/
└── Controller_F411/       STM32CubeIDE source and configuration
Hardware/
└── STM32F4XX_FUSE_LOGIC/  Schematics, PCB and production files
Documentation/             Hardware, testing, roadmap and release notes
.github/                    Issue and pull-request templates
```

## Build and setup

1. Read [the hardware notes](Documentation/HARDWARE.md) and [the bench-test guide](Documentation/TESTING.md) before connecting receiver or output wiring.
2. Install STM32CubeIDE.
3. Import `Firmware/Controller_F411` as an existing STM32CubeIDE project. Its IDE project name is `Multi_Fuse`.
4. Review the MCU, clock, GPIO and receiver-input configuration for your board revision.
5. Build with STM32CubeIDE. A clean-clone build and a universal flashing procedure have not yet been documented.
6. Bench-test with channel loads disconnected or safely current-limited before connecting external equipment.

## Safety

This project connects RC receiver signals to external switched loads. Incorrect wiring, firmware defects or signal-loss behaviour can cause unexpected activation.

- Verify signal voltage and common ground before connecting a receiver.
- Do not assume receiver outputs or MCU pins are 5 V tolerant.
- Drive external loads through suitable driver circuitry and a correctly rated power supply.
- Validate startup, signal-loss and power-sequencing behaviour on the bench.
- Do not use this early-stage project in flight-critical or other safety-critical systems.
- Never connect or disconnect wiring while powered unless the hardware is designed for it.

## Contributing

Contributions to firmware, protocol support, testing, documentation and hardware validation are welcome. Read [CONTRIBUTING.md](CONTRIBUTING.md), check existing issues, and include reproducible steps and actual test results.

## Roadmap

Priorities are receiver validation, output and failsafe testing, CRSF input, and improved diagnostics and documentation. See [the roadmap](Documentation/ROADMAP.md) and [the launch plan](LAUNCH_PLAN.md).

## License

The `LICENSE` file currently contains a placeholder for GPL-3.0-only, not the complete license text. Replace it with the complete license and confirm third-party code provenance before a public source release. Hardware files may require a separate license.

## Project links

- Repository: <https://github.com/Zameel-Byte/multi-fuse-trigger>
- Issues and discussions: use the repository tabs.
