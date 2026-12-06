# Multi Fuse hardware notes

## Firmware target

- MCU: STM32F411CCU6
- Board: STM32 Black Pill
- Receiver: RadioMaster ER4 ELRS PWM tested; startup-order recovery remains unresolved. ER5 is not yet tested.

The PCB schematic currently identifies an STM32F411CEU6, while the firmware project targets an STM32F411CCU6. Confirm the fitted part and verify the schematic, PCB, firmware configuration and board pinout agree before fabrication or use.

## Current signal assignments

| Function | MCU pin | Notes |
|---|---|---|
| Receiver trigger input (CH2) | PB15 | PWM input |
| Receiver mode input (CH3) | PB14 | PWM input |
| Status LED | PC13 | Onboard LED, active LOW |
| Output CH1 | PB3 | Verify debug/SWO pin configuration |
| Output CH2 | PB8 | |
| Output CH3 | PB5 | |
| Output CH4 | PB6 | |
| Output CH5 | PB7 | |
| Output CH6 | PA7 | |
| Output CH7 | PB1 | |
| Output CH8 | PA6 | |
| Output CH9 | PB10 | |
| Output CH10 | PB12 | |

The ten output GPIOs are driver-control signals, not load-power connections. Verify the driver circuit, current limits, exact board/package pinout, debug configuration and firmware GPIO initialization before wiring.

## Electrical checks

- Establish a common ground between receiver and MCU.
- Confirm receiver output voltage and MCU input tolerance.
- Do not assume 5 V tolerance.
- Use suitable level shifting if required.
- Do not draw external load current directly through MCU GPIO pins. Use appropriate driver circuitry and a correctly rated power supply.
- Confirm power sequencing and brownout behaviour.

## CRSF wiring

CRSF is not implemented yet. Before adding it, document the selected UART pins, signal direction, voltage levels, inversion requirements, baud rate and receiver configuration. Verify these details for the selected receiver; do not infer them from PWM wiring.
