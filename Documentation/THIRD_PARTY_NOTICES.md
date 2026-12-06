# Third-party components and license status

This file records the license notices found in the repository. It is not a
legal compatibility determination. Keep each component's original license
file and notices with that component.

| Component | Location | Notice present in repository |
|---|---|---|
| CMSIS core and device headers | `Firmware/Controller_F411/Drivers/CMSIS/` | Apache License 2.0; device subfolder also contains a ST notice |
| STM32F4 HAL driver | `Firmware/Controller_F411/Drivers/STM32F4xx_HAL_Driver/` | ST SLA0044 terms; fallback notice refers to BSD-3-Clause if distributed outside its software package |
| STM32 USB device library | `Firmware/Controller_F411/Middlewares/ST/STM32_USB_Device_Library/` | ST SLA0044 terms |
| Project firmware and documentation | Repository root and application sources | Software license unresolved; the project previously stated an intention to use GPL-3.0-only |
| Original Multi Fuse hardware design | `Hardware/` | CERN-OHL-S-2.0; see `Hardware/LICENSE` |
| KiCad library and model references | `Hardware/` | SamacSys assets are referenced; their separate terms and redistribution status have not been verified |

The checked-in ST HAL and USB license texts state that those components must
not be used under “Open Source Terms.” No `Package_license` file was found in
the vendored firmware tree. This may conflict with the intended GPL-3.0-only
software license; do not assume one license applies to every file or that the
firmware is ready for redistribution under a single open-source license.
Resolve the license and distribution model with the relevant rights holders
or qualified counsel before publishing a firmware release. The hardware
license covers only original design material; third-party assets remain under
their own terms.

The upstream component license files are:

- [`CMSIS/LICENSE.txt`](../Firmware/Controller_F411/Drivers/CMSIS/LICENSE.txt)
- [`STM32F4xx_HAL_Driver/LICENSE.txt`](../Firmware/Controller_F411/Drivers/STM32F4xx_HAL_Driver/LICENSE.txt)
- [`STM32_USB_Device_Library/LICENSE.txt`](../Firmware/Controller_F411/Middlewares/ST/STM32_USB_Device_Library/LICENSE.txt)
