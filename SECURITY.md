# Security Policy

## Scope

Multi Fuse is early-stage embedded firmware for an STM32F411CCU6 target. Security reports involving receiver input parsing, unsafe configuration handling, unintended channel activation, memory corruption or other exploitable behaviour are welcome.

## Reporting a vulnerability

Please do not publish exploitable details in a public issue before maintainers have had a reasonable opportunity to investigate.

Use GitHub's **Report a vulnerability** feature if private vulnerability reporting is enabled. Otherwise, contact the maintainers through the private contact method listed on the GitHub profile.

Include the affected commit or release, hardware target, impact, reproduction steps and any safe proof-of-concept details.

## Supported versions

No stable release support policy has been established yet. Until a release policy is published, assume that only the latest development revision is being investigated.

## Safety note

Do not use this early-stage project in flight-critical or other safety-critical applications. A security fix does not by itself establish functional safety.
