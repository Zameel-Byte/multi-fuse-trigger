# Multi Fuse release checklist

The repository is in early development. Do not tag a stable release or describe the hardware as production-ready until the relevant items are complete.

## Source and legal

- [ ] Confirm Multi Fuse project name and repository ownership
- [ ] Review all source files for third-party code and license compatibility
- [ ] Select and apply a software license compatible with all included software components
- [ ] Resolve the ST SLA0044 notices in the bundled HAL and USB middleware against the intended project license
- [x] Choose and add CERN-OHL-S-2.0 for original hardware design files
- [ ] Verify and attribute third-party SamacSys symbol, footprint and 3D-model assets
- [ ] Add clear license/provenance notices for vendored STM32 and USB middleware
- [ ] Remove credentials, secrets and private receiver data

## Reproducibility

- [ ] Commit complete STM32CubeIDE project
- [ ] Document required STM32CubeIDE version and GNU Arm toolchain version
- [ ] Document STM32F411CCU6 target, exact board revision and build configuration
- [ ] Confirm command-line and STM32CubeIDE builds from a fresh clone
- [ ] Document flashing and recovery procedure

## Hardware and testing

- [ ] Confirm the firmware image selected for each physical board matches its MCU marking and board revision
- [ ] Confirm pin map against actual schematic and board
- [ ] Add wiring diagram
- [ ] Run and record KiCad ERC and DRC on the release revision
- [ ] Regenerate and verify BOM, placement, Gerber and drill outputs from the release revision
- [ ] Record exact receiver model/variant and firmware versions
- [ ] Add PWM startup and signal-loss test results
- [ ] Confirm channel-output driver and electrical limits
- [ ] Clearly label untested features

## GitHub

- [ ] Enable Issues
- [ ] Enable Discussions
- [ ] Add repository topics
- [ ] Add social preview image
- [ ] Add a first milestone and labels
- [ ] Add a release with build artifacts only after validation
- [ ] Add funding links only after accounts and intended use are verified
