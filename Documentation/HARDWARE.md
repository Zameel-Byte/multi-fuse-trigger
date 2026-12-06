# Multi Fuse hardware notes

## Hardware revisions and status

There are two hardware targets in this repository. They share the firmware
peripheral configuration but have different flash capacities and build images:

- **Development board:** STM32F411CCU6 Black Pill (256 KiB Flash).
- **Custom PCB design:** the schematic, board and BOM specify an STM32F411CEU6 (512 KiB Flash).

The command-line build supports both parts and selects the matching flash
size. The checked-in STM32CubeIDE project targets CCU6. The custom PCB and its
fabrication outputs remain unverified; do not treat them as a ready-to-order
production package. Confirm the intended MCU, footprint, memory size, firmware
image, pinout and board revision before fabrication or use.

The RadioMaster ER4 ELRS receiver's individual PWM outputs have been bench-tested, but startup-order and receiver power-cycle recovery still need repeatable validation. The ER5 model under evaluation is the ER5A V2; it has not been tested on this board. RadioMaster lists the [ER5A V2](https://radiomasterrc.com/products/er5a-v2-2-4ghz-elrs-pwm-receiver) and [ER5C V2](https://radiomasterrc.com/products/er5c-v2-2-4ghz-elrs-pwm-receiver) as ELRS PWM receivers. When using their PWM outputs, the receiver-to-controller interface is PWM, not CRSF serial. The firmware's generic PWM capture does not identify a receiver model, so compatibility is expected only if the configured PWM outputs, channel mapping, signal voltage and timing match the board inputs. ER5C V2 has not been tested either.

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

## Using the KiCad files

1. Open `STM32F4XX_FUSE_LOGIC.kicad_pro` in a compatible KiCad version.
2. Review the complete schematic hierarchy and PCB against the intended MCU and board revision.
3. Run schematic electrical-rule checks and PCB design-rule checks; resolve or explicitly document all violations.
4. Regenerate the BOM, placement data and Gerber/drill outputs from the reviewed PCB.
5. Compare the regenerated outputs with the files in `production/`; never assume checked-in exports match the current board.
6. Only order boards after the MCU variant, pin mapping, clearances, BOM availability, licenses and fabrication outputs have been reviewed.

The `production/` directory contains a BOM, component-placement data, board STEP export, Gerber archive and individual Gerber/drill files. These files are included for review and reproducibility; their presence does not indicate a validated manufacturing release.

KiCad `.kicad_prl` files are per-user application settings and should not be committed. A workstation-specific 3D model path may also be missing on other machines; this does not change the electrical or fabrication data.

The original design files in the [`Hardware/`](../Hardware/) directory are
licensed under CERN-OHL-S-2.0; see [the license](../Hardware/LICENSE) and
[scope notice](../Hardware/README.md). Third-party library content remains
under its own terms.

## Electrical checks

- Establish a common ground between receiver and MCU.
- Confirm receiver output voltage and MCU input tolerance.
- Do not assume 5 V tolerance.
- Use suitable level shifting if required.
- Do not draw external load current directly through MCU GPIO pins. Use appropriate driver circuitry and a correctly rated power supply.
- Confirm power sequencing and brownout behaviour.

## CRSF wiring

CRSF is not implemented yet. Before adding it, document the selected UART pins, signal direction, voltage levels, inversion requirements, baud rate and receiver configuration. Verify these details for the selected receiver; do not infer them from PWM wiring.
