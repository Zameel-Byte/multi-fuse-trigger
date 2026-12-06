MCU ?= CCU6

ifeq ($(MCU),CCU6)
FLASH_SIZE_BYTES := 262144
else ifeq ($(MCU),CEU6)
FLASH_SIZE_BYTES := 524288
else
$(error Unsupported MCU '$(MCU)'; choose CCU6 or CEU6)
endif

PROJECT := Multi_Fuse_$(MCU)
BUILD_DIR ?= build/$(MCU)

CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE := arm-none-eabi-size

CPU_FLAGS := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CPPFLAGS += -DUSE_HAL_DRIVER -DSTM32F411xE
CPPFLAGS += -ICore/Inc
CPPFLAGS += -IDrivers/STM32F4xx_HAL_Driver/Inc
CPPFLAGS += -IDrivers/STM32F4xx_HAL_Driver/Inc/Legacy
CPPFLAGS += -IDrivers/CMSIS/Device/ST/STM32F4xx/Include
CPPFLAGS += -IDrivers/CMSIS/Include
CPPFLAGS += -IMiddlewares/ST/STM32_USB_Device_Library/Core/Inc
CPPFLAGS += -IMiddlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc
CPPFLAGS += -IUSB_DEVICE/App
CPPFLAGS += -IUSB_DEVICE/Target

CFLAGS ?= -std=gnu11 -O0 -g3 -Wall -Wextra
CFLAGS += -ffunction-sections -fdata-sections
ASFLAGS += $(CPU_FLAGS) -g3
LDFLAGS += $(CPU_FLAGS)
LDFLAGS += -TSTM32F411CCUX_FLASH.ld
LDFLAGS += -Wl,--defsym=__flash_size__=$(FLASH_SIZE_BYTES)
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,-Map=$(BUILD_DIR)/$(PROJECT).map
LDFLAGS += --specs=nano.specs --specs=nosys.specs
LDLIBS += -lc -lm

C_SOURCES := $(wildcard Core/Src/*.c)
C_SOURCES += $(wildcard Drivers/STM32F4xx_HAL_Driver/Src/*.c)
C_SOURCES += $(wildcard Middlewares/ST/STM32_USB_Device_Library/Core/Src/*.c)
C_SOURCES += $(wildcard Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Src/*.c)
C_SOURCES += $(wildcard USB_DEVICE/App/*.c)
C_SOURCES += $(wildcard USB_DEVICE/Target/*.c)
ASM_SOURCES := Core/Startup/startup_stm32f411ccux.s

OBJECTS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
OBJECTS += $(patsubst %.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))
DEPFILES := $(patsubst %.c,$(BUILD_DIR)/%.d,$(C_SOURCES))
ELF := $(BUILD_DIR)/$(PROJECT).elf
HEX := $(BUILD_DIR)/$(PROJECT).hex
BIN := $(BUILD_DIR)/$(PROJECT).bin

.PHONY: all clean

all: $(ELF) $(HEX) $(BIN)

$(ELF): $(OBJECTS) STM32F411CCUX_FLASH.ld
	@mkdir -p $(@D)
	$(CC) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $@
	$(SIZE) $@

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(CPU_FLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(@D)
	$(CC) $(ASFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPFILES)
