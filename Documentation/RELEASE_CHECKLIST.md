# First public release checklist

Do not tag a stable release until the relevant items are complete.

## Source and legal

- [ ] Confirm project name availability and repository ownership
- [ ] Review all source files for third-party code and license compatibility
- [ ] Replace LICENSE placeholder with complete GPL-3.0 text
- [ ] Confirm whether hardware files are included and choose a separate hardware license
- [ ] Remove credentials, secrets and private receiver data

## Reproducibility

- [ ] Commit complete STM32CubeIDE project
- [ ] Document required STM32CubeIDE version
- [ ] Document build configuration and target MCU
- [ ] Confirm clean build from a fresh clone
- [ ] Document flashing and recovery procedure

## Hardware and testing

- [ ] Confirm pin map against actual schematic/board
- [ ] Add wiring diagram
- [ ] Record receiver and firmware versions
- [ ] Add PWM startup and signal-loss test results
- [ ] Confirm LED output electrical limits
- [ ] Clearly label untested features

## GitHub

- [ ] Enable Issues
- [ ] Enable Discussions
- [ ] Add repository topics
- [ ] Add social preview image
- [ ] Add a first milestone and labels
- [ ] Add a release with build artifacts only after validation
- [ ] Add funding links only after accounts and intended use are verified
