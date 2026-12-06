# Building the firmware

## Supported target

The repository supports two STM32F411 variants with separate firmware images:

- STM32F411CCU6 (256 KiB Flash), used by the development Black Pill.
- STM32F411CEU6 (512 KiB Flash), specified by the custom PCB design.

The peripheral code is shared; the build selects the correct flash size for
each MCU. Confirm the fitted MCU and board revision before flashing.

## Command-line build

The repository includes the required STM32 HAL, CMSIS and USB device-library
sources. A command-line build needs GNU Make, the GNU Arm Embedded Toolchain
(`arm-none-eabi-gcc`, `arm-none-eabi-objcopy`, and `arm-none-eabi-size`) and the
toolchain's Newlib libraries.

On Debian or Ubuntu:

```sh
sudo apt-get update
sudo apt-get install make gcc-arm-none-eabi libnewlib-arm-none-eabi
make -C Firmware/Controller_F411
make -C Firmware/Controller_F411 MCU=CEU6
```

The first command builds the CCU6 target; the second builds the CEU6 target.
The targets have separate output directories and create:

```text
Firmware/Controller_F411/build/CCU6/Multi_Fuse_CCU6.elf
Firmware/Controller_F411/build/CCU6/Multi_Fuse_CCU6.hex
Firmware/Controller_F411/build/CCU6/Multi_Fuse_CCU6.bin
Firmware/Controller_F411/build/CEU6/Multi_Fuse_CEU6.elf
Firmware/Controller_F411/build/CEU6/Multi_Fuse_CEU6.hex
Firmware/Controller_F411/build/CEU6/Multi_Fuse_CEU6.bin
```

To remove generated files:

```sh
make -C Firmware/Controller_F411 clean
```

The build uses `STM32F411CCUX_FLASH.ld`, selecting the variant's flash size at
link time. It does not flash the MCU. Use STM32CubeIDE and a compatible
ST-Link/debug probe to program and debug the target.

## STM32CubeIDE build

1. Install STM32CubeIDE with its bundled GNU Arm toolchain.
2. Clone the repository, then import `Firmware/Controller_F411` as an existing
   STM32CubeIDE project.
3. Select the `Debug` or `Release` build configuration.
4. Build the `Multi_Fuse` project.
5. Find the generated firmware under the selected configuration's output
   directory (`Debug/` or `Release/`).

The checked-in STM32CubeIDE configuration targets CCU6. Use the command-line
build for CEU6 unless you update and verify a matching CubeIDE configuration.
Do not flash an image without confirming its target and reviewing the board's
clock, pin, linker and peripheral configuration.

## Verification

GitHub Actions runs the host-side PWM regression tests and builds both
STM32F411 variants from a clean checkout, then checks the linked Flash-region
size for each image. These checks do not verify flashing, receiver behavior,
electrical safety or hardware operation.
