# Building the firmware

## Supported target

The current firmware project targets an STM32F411CCU6 and uses the included
STM32CubeIDE project and STM32F4 HAL sources. The custom PCB files currently
specify an STM32F411CEU6; that hardware mismatch must be resolved before
fabricating or using that PCB. See [the hardware notes](HARDWARE.md).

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
```

The default build creates:

```text
Firmware/Controller_F411/build/Multi_Fuse.elf
Firmware/Controller_F411/build/Multi_Fuse.hex
Firmware/Controller_F411/build/Multi_Fuse.bin
```

To remove generated files:

```sh
make -C Firmware/Controller_F411 clean
```

The build uses the checked-in `STM32F411CCUX_FLASH.ld` linker script. It does
not flash the MCU. Use STM32CubeIDE and a compatible ST-Link/debug probe to
program and debug the target. Confirm the MCU marking and board revision
before flashing.

## STM32CubeIDE build

1. Install STM32CubeIDE with its bundled GNU Arm toolchain.
2. Clone the repository, then import `Firmware/Controller_F411` as an existing
   STM32CubeIDE project.
3. Select the `Debug` or `Release` build configuration.
4. Build the `Multi_Fuse` project.
5. Find the generated firmware under the selected configuration's output
   directory (`Debug/` or `Release/`).

Do not use a firmware image on a different board or MCU variant without
reviewing clock, pin, linker and peripheral configuration.

## Verification

GitHub Actions runs the host-side PWM regression tests and builds the
STM32F411 firmware from a clean checkout. The build verifies compilation and
linking only; it does not verify flashing, receiver behavior, electrical
safety or hardware operation.
