# Multi Fuse roadmap

This roadmap is a planning document, not a promise of delivery dates. Priorities may change based on testing and community feedback.

## Milestone 0 — Public project foundation

- [ ] Publish repository and project documentation
- [ ] Confirm license and third-party code provenance
- [x] Add a reproducible GNU Arm command-line firmware build
- [ ] Verify STM32CubeIDE clean-clone build
- [ ] Document board wiring and pin assignments
- [x] Provide separate CCU6 and CEU6 command-line firmware builds
- [ ] Validate the CEU6 custom PCB and its manufacturing outputs
- [ ] Establish baseline build and bench-test procedure
- [x] Select and apply CERN-OHL-S-2.0 to original hardware design files

## Milestone 1 — PWM reliability

- [ ] Verify timer clock and prescaler calculations
- [ ] Verify input capture on PB15 and PB14
- [ ] Handle startup ordering and receiver boot delays
- [ ] Reject stale and out-of-range pulse measurements
- [ ] Add signal timeout and safe default behaviour
- [ ] Test repeated cold starts and power cycles
- [ ] Reproduce and resolve the ER4 receiver startup / power-cycle recovery issue
- [ ] Validate all ten channel outputs and external driver limits
- [ ] Publish ER4 results; test ER5A V2 and, separately, ER5C V2 if pursued

## Milestone 2 — CRSF input

- [ ] Select and document UART pin assignment
- [ ] Verify receiver electrical levels and wiring
- [ ] Implement UART reception, preferably with DMA/idle handling where appropriate
- [ ] Validate frame type, length and CRC
- [ ] Decode channel data
- [ ] Decode link statistics where useful
- [ ] Handle failsafe and stale-frame timeout
- [ ] Add tests using captured valid and invalid frames

## Milestone 3 — Shared input and application layer

- [ ] Define a common receiver-input interface
- [ ] Keep PWM and CRSF transport/decoding separate
- [ ] Map normalized channel data to trigger and mode logic
- [ ] Add configurable channel mapping
- [ ] Document safe defaults and signal-loss behaviour

## Milestone 4 — Configuration and diagnostics

- [ ] Improve USB diagnostic interface
- [ ] Add configuration storage with validation
- [ ] Add version and build identification
- [ ] Evaluate a safe firmware update / bootloader design

## Milestone 5 — Platform expansion

- [ ] Document hardware revision process
- [ ] Add additional MCU targets based on contributor interest
- [ ] Publish hardware design files if available and licensed
- [ ] Establish automated build and regression testing
