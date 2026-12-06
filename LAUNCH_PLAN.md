# Multi Fuse — Public launch plan

## Positioning

Multi Fuse is an open-source STM32-based RC Channel control platform. It starts with an STM32F411CCU6 Black Pill implementation and aims to support multiple receiver input methods, beginning with native PWM and planned CRSF support.

## Before announcing

1. Publish the repository with a complete, reproducible source tree.
2. Replace the license placeholder with the full GPL-3.0 text after checking code provenance.
3. Add actual wiring diagrams and confirm all pin assignments.
4. Add build and flash instructions.
5. Separate implemented, tested, planned and experimental features.
6. Add a short bench demonstration video showing the current working firmware.
7. Create GitHub Discussions and a first milestone.
8. Create a list of specific contributor tasks.

## First public milestones

- PWM input reliability and receiver startup behaviour.
- RadioMaster ER4 / PWM validation.
- CRSF UART input backend.
- Signal-loss and failsafe behaviour.
- USB diagnostics and documentation.

## Where to share

- GitHub: canonical source, issues, discussions and releases.
- Hackaday.io: engineering logs and prototype progress.
- Reddit: relevant STM32, embedded and RC communities; follow each community's self-promotion rules.
- RC / FPV forums and Discord communities: seek testers and protocol feedback.
- YouTube: concise demonstrations and development updates.

Avoid posting the same promotional message repeatedly. Share useful technical progress, measurements, fixes and lessons learned.

## Launch sequence

### Post 1 — Project introduction
Explain the problem, current hardware, what works today, what is experimental and why the project is open source.

### Post 2 — PWM engineering update
Show measured PWM input behaviour, startup-order testing and the fixes or open issues. Include receiver model and test setup.

### Post 3 — CRSF development call
Invite contributors to help design and test a separate UART-based CRSF input backend, including frame validation and failsafe handling.

### Post 4 — Community hardware test
Ask users to test with their receiver/board combinations and submit structured results through GitHub Issues.

## Asking for support

Ask for specific support, not just donations:

- Firmware contributors for PWM and CRSF.
- Testers with different ELRS receivers.
- Engineers to review timer, UART and failsafe design.
- Documentation and hardware validation contributors.
- Optional financial support for prototype PCBs, components and test equipment.

Publish a transparent funding note describing what money will be used for. Do not imply that donations guarantee features or delivery dates.

## Launch announcement draft

Multi Fuse is an open-source STM32-based RC LED control platform.

The project starts with an STM32F411CCU6 Black Pill implementation and aims to grow into a flexible RC electronics platform with native PWM and CRSF receiver input support, configurable control logic, Channel outputs and better diagnostics.

The immediate engineering focus is making PWM input reliable across receiver startup conditions, validating RadioMaster ER4 / PWM behaviour, and developing a clean CRSF input backend.

I'm opening development to the community. I would appreciate help with firmware, protocol implementation, receiver testing, hardware validation, documentation and constructive feedback.

If you have an STM32, ELRS receiver or embedded development experience, please follow the repository, open an issue or join the discussions.

The project is early-stage, and the roadmap will be driven by measured testing and community contributions.

**Built openly. Improved together.**
