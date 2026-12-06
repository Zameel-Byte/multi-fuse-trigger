# Multi Fuse Trigger

**An open-source STM32-based RC LED control platform.**

Multi Fuse is a community-driven firmware project for controlling channel outputs from RC receiver inputs. The initial target is the STM32F411CCU6 Black Pill board. The architecture is intended to grow to support multiple receiver protocols, including native PWM and CRSF.

> **Project status:** Early development. This repository scaffold describes the project direction; not every listed feature is implemented or validated yet.

**Built openly. Improved together.**

## Goals

- Reliable RC receiver input handling.
- Native PWM input support.
- CRSF serial input support.
- Configurable trigger and mode logic.
- Multiple channel output control.
- USB-based diagnostics.
- Clear hardware and firmware documentation.
- A maintainable architecture that welcomes community contributions.

## Current hardware target

| Item | Current target / assignment |
|---|---|
| MCU | STM32F411CCU6 |
| Board | STM32 Black Pill |
| IDE | STM32CubeIDE |
| Trigger input | PB15 — receiver CH2 PWM |
| Mode input | PB14 — receiver CH3 PWM |
| Status LED | PC13 — active LOW |
| LED outputs | PB3, PB8, PB5, PB6, PB7, PA7, PB1, PA6, PB10, PB12 |
| Receiver used for initial testing | RadioMaster ER4; other pwm receiver compatibility to be tested |
| Additional input protocol | CRSF — planned |

Pin assignments are the current firmware design notes, not a guarantee that every pin is available on every Black Pill variant or board revision. Check the hardware and build configuration before wiring.

## Feature status

| Feature | Status |
|---|---|
| STM32F411CCU6 target | Current target |
| 10 GPIO channel outputs | Existing firmware design |
| PWM trigger input | Under development / validation |
| PWM mode input | Under development / validation |
| RadioMaster ER4 testing | In progress |
| FrSky X8R testing | Planned |
| USB diagnostics | Under development |
| CRSF input | Planned |
| Receiver failsafe handling | Planned |
| Configurable channel mapping | Planned |
| Firmware update / bootloader | Planned |
| Additional MCU targets | Future |

A feature is not considered **supported** until its implementation, wiring, limitations and test results are documented.

## Repository layout

```text
OpenRC-LED/
├── Firmware/
│   └── STM32F411/
├── Hardware/
│   ├── Schematics/
│   ├── PCB/
│   └── Pinout/
├── Documentation/
├── Tests/
├── .github/
│   ├── ISSUE_TEMPLATE/
│   └── PULL_REQUEST_TEMPLATE.md
├── README.md
├── CONTRIBUTING.md
├── CODE_OF_CONDUCT.md
├── SECURITY.md
└── LICENSE
```

The firmware folders should be populated with the actual STM32CubeIDE project before publishing a firmware release. Do not upload generated build output, local IDE metadata, secrets, receiver binding data or unrelated personal files.

## Getting started

1. Read the hardware notes in `Documentation/` before connecting a receiver.
2. Install STM32CubeIDE.
3. Open the STM32F411 project once it has been added to this repository.
4. Review the configured clock tree, GPIO assignments, timer channels and UART settings.
5. Build the firmware.
6. Test with the LED outputs disconnected or current-limited first.
7. Verify receiver signal loss and startup behaviour before connecting the system to a live RC platform.

**There is not yet a verified, universal build-and-flash procedure.** It will be added with the first reproducible source release.

## Safety

This project interfaces with RC receiver signals and external loads. Incorrect wiring, firmware defects, timer configuration or failsafe behaviour can cause unexpected outputs.

- Verify voltage levels and common ground before connecting signals.
- Do not assume a receiver output is 5 V tolerant.
- Use appropriate current limiting and power switching for LED loads.
- Test failsafe and signal-loss behaviour on the bench.
- Do not use experimental firmware in safety-critical or flight-critical systems.
- Never connect or disconnect wiring while the system is powered unless the hardware is designed for it.

## Contributing

Contributions are welcome: firmware, protocol support, testing, documentation, hardware validation and bug reports.

Please read [CONTRIBUTING.md](CONTRIBUTING.md), check existing issues and include clear reproduction steps and test details.

## Roadmap

1. Stabilize PWM capture and validate startup behaviour with supported receivers.
2. Establish reliable trigger and mode decoding.
3. Add CRSF as a separate UART-based input backend.
4. Add signal-loss detection, failsafe handling and channel mapping.
5. Improve diagnostics, configuration and documentation.
6. Expand hardware and MCU support based on community testing.

See the GitHub Issues and Projects pages for the active work list.

## Support the project

Open-source contributions are the most valuable support. Testing on different receivers and boards, reporting reproducible bugs, improving documentation and submitting reviewed pull requests all help.

Financial contributions may be added later to support prototype PCBs, components, test equipment and development. Any funding page should explain how funds will be used and report progress transparently.

## License

Firmware source code is intended to be licensed under **GNU General Public License v3.0 only (GPL-3.0-only)**. Confirm that all included code can be distributed under this license and add the complete GPL-3.0 license text before the first public source release.

Hardware design files, if published, should receive a separately selected open-hardware license. Do not assume the firmware license automatically covers hardware files.

## Project links

- Repository: `https://github.com/Zameel-Byte/multi-fuse-trigger`
- Discussions: enable GitHub Discussions after creating the repository.
- Issues: use the repository Issues tab.
- Funding: add a verified funding link only after setting up the relevant account.
