# Contributing to Multi Fuse

Thank you for helping improve Multi Fuse. Contributions of code, testing, documentation, hardware validation and issue reports are welcome.

## Before you start

1. Search open and closed issues to avoid duplicate work.
2. For substantial changes, open an issue or Discussion first.
3. Keep changes focused and explain the problem they solve.
4. Never include credentials, private receiver data or personal information in commits or logs.

## Good first contributions

- Reproduce and document PWM input behaviour.
- Test startup order with RadioMaster ER4, ER5 and other PWM receivers; report measured results.
- Record timer/channel configuration and measured pulse widths.
- Improve USB diagnostic messages.
- Add CRSF protocol research, decoder tests or documentation.
- Validate channel-output behaviour and document board revisions.
- Improve setup and troubleshooting instructions.

## Bug reports

Include:

- Board and MCU marking.
- Firmware commit or release.
- STM32CubeIDE version and relevant build settings.
- Receiver make/model and firmware version, if known.
- Wiring, signal voltage and common-ground details.
- Expected behaviour and actual behaviour.
- Reproduction steps.
- Serial/USB logs and logic-analyser or oscilloscope captures where useful.
- Whether the issue is repeatable after a power cycle.

Do not post private binding phrases, Wi-Fi credentials, personal data or unrelated logs.

## Pull requests

- Use a descriptive branch name, such as `fix/pwm-input-timeout` or `feature/crsf-input`.
- Keep each pull request focused.
- Explain the motivation and implementation.
- Include test steps and actual results.
- Update documentation and feature status.
- Identify hardware tested, or state clearly that the change is untested on hardware.
- Avoid unrelated formatting changes.
- Do not claim hardware validation that has not been performed.

## Firmware expectations

- Prefer small, testable modules.
- Keep protocol-specific decoding separate from application trigger/mode logic.
- Document timer, DMA, UART and interrupt assumptions.
- Handle invalid, stale and missing receiver data explicitly.
- Avoid blocking operations in timing-sensitive paths.
- Use clear units in names and logs (for example, `pulse_us`).
- Preserve existing behaviour unless the change intentionally modifies it.
- Include boundary-condition tests where practical.

## CRSF contributions

CRSF should be implemented as a distinct serial input backend, not mixed into PWM timer-capture code. Document UART configuration, baud rate, frame validation, channel decoding, link statistics and failsafe handling. Confirm electrical signal levels and inversion requirements for the specific receiver hardware.

## Code style

Follow the style of the surrounding code. Use meaningful names, consistent indentation and comments to explain hardware-specific decisions rather than restating obvious code.

## Licensing

The project-wide license is not finalized. Do not assume a contribution can be redistributed under a particular license until the maintainers resolve the project licensing. Do not submit code copied from sources with incompatible terms. Identify third-party code and its license clearly.

The root `LICENSE` records unresolved software licensing, and bundled STM32 components carry separate terms. Do not assume every file is covered by one project-wide license; see [the third-party notices](Documentation/THIRD_PARTY_NOTICES.md). License compatibility must be resolved before a release.
