# Hardware notes

## Initial target

- MCU: STM32F401CCU6
- Board: STM32 Black Pill
- Receiver: RadioMaster ER4 initially; All PWM receiver Planned

## Current signal assignments

| Function | MCU pin | Notes |
|---|---|---|
| Trigger PWM | PB15 | Receiver CH2 |
| Mode PWM | PB14 | Receiver CH3 |
| Status LED | PC13 | Onboard LED, active LOW |
| LED output 1 | PB3 | Verify alternate-function/debug configuration |
| LED output 2 | PB8 | |
| LED output 3 | PB5 | |
| LED output 4 | PB6 | |
| LED output 5 | PB7 | |
| LED output 6 | PA7 | |
| LED output 7 | PB1 | |
| LED output 8 | PA6 | |
| LED output 9 | PB10 | |
| LED output 10 | PB12 | |

These are firmware design assignments and must be checked against the exact board, package pinout, debug configuration and project GPIO initialization before wiring.

## Electrical checks

- Establish a common ground between receiver and MCU.
- Confirm receiver output voltage and MCU input tolerance.
- Do not assume 5 V tolerance.
- Use suitable level shifting if required.
- Ensure external LED current does not flow through MCU GPIO pins beyond their ratings. Use appropriate driver circuitry and power supply.
- Confirm power sequencing and brownout behaviour.

## CRSF wiring

CRSF is a serial protocol. The eventual hardware guide must specify the selected UART TX/RX pins, signal direction, voltage levels, inversion requirements (if any), baud rate and receiver configuration. These details must be verified for the selected receiver; do not infer them from PWM wiring.
