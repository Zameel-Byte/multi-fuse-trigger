# Multi Fuse — Public launch plan

The repository is publicly accessible, but the project is not yet ready to be promoted as a complete open-source software and hardware release. Resolve the software-license and hardware-validation issues below before announcing it as such.

## Positioning

Multi Fuse is an RC receiver-controlled, ten-channel output-controller project developed in public. The current firmware targets an STM32F411CCU6 Black Pill and reads PWM trigger and mode signals. CRSF support is planned, not implemented. See [third-party notices](Documentation/THIRD_PARTY_NOTICES.md) for unresolved license status.

## Before announcing

1. Resolve the intended project license against bundled third-party licenses; replace the root license placeholder only after confirmation.
2. Verify third-party KiCad assets and confirm CERN-OHL-S-2.0 applies only to original design files.
3. Verify both STM32F411CCU6 and STM32F411CEU6 build targets and confirm the physical board variant before flashing or fabrication.
4. Verify the command-line firmware build and document the flashing procedure for each supported board.
5. Separate implemented, tested, planned and experimental features using recorded test results.
6. Run KiCad ERC/DRC and regenerate manufacturing outputs from a reviewed board revision.
7. Add a short bench demonstration only after the hardware behavior and safety limits are validated.
8. Enable GitHub Discussions and add a first milestone and specific contributor tasks.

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
Explain the problem, current hardware, implemented firmware behaviour and what still needs testing. Call it open source only after licensing is resolved.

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

Multi Fuse is an RC receiver-controlled, ten-channel output-controller project developed in public.

The current firmware targets an STM32F411CCU6 Black Pill. It reads PWM trigger and mode signals and controls ten output channels. CRSF input and configurable channel mapping are planned; hardware validation and receiver compatibility still need to be documented.

The repository is not yet ready for a complete open-source software release: third-party license compatibility needs review, and custom-PCB fabrication outputs need hardware validation. The immediate engineering focus is validating PWM startup and signal-loss behaviour, documenting RadioMaster ER4 / ER5 testing, and developing a separate CRSF input backend.

Development is open to the community. Help with firmware, protocol implementation, receiver testing, hardware validation, documentation and constructive feedback is welcome.

If you have an STM32, ELRS receiver or embedded development experience, please follow the repository, open an issue or join the discussions.

The project is early-stage, and the roadmap will be driven by measured testing and community contributions.

**Built openly. Improved together.**
