TARGET := quadcopter
BUILD_DIR := build

ARM_CC := arm-none-eabi-gcc
ARM_OBJCOPY := arm-none-eabi-objcopy
ARM_SIZE := arm-none-eabi-size
HOST_CC := gcc

ARM_C_SOURCES := \
	Src/main.c \
	Src/hal/clock_timer.c \
	Src/hal/led_actuators.c \
	Src/app/l3gd20.c \
	Src/app/lsm303dlhc.c \
	Src/app/complementary_filter.c \
	Src/app/pid_controller.c \
	Src/app/state_machine.c \
	Src/app/actuator_pwm_esc_stub.c
ARM_ASM_SOURCES := Src/startup_stm32f303xc.s

INCLUDES := -IInclude -IInclude/app -Icmsis
CFLAGS := -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard \
	-DSTM32F303xC -std=c11 -Wall -Wextra -ffunction-sections -fdata-sections \
	-fno-builtin $(INCLUDES)
ASMFLAGS := -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard
LDFLAGS := -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard \
	-TLinker/STM32F303VCTx_FLASH.ld -nostartfiles -Wl,--gc-sections,-Map=$(BUILD_DIR)/$(TARGET).map

ARM_OBJECTS := $(addprefix $(BUILD_DIR)/,$(ARM_C_SOURCES:.c=.o))
ARM_ASM_OBJECTS := $(addprefix $(BUILD_DIR)/,$(ARM_ASM_SOURCES:.s=.o))

.PHONY: all clean host-test test

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(ARM_CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(ARM_CC) $(ASMFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(ARM_OBJECTS) $(ARM_ASM_OBJECTS)
	@mkdir -p $(dir $@)
	$(ARM_CC) $(LDFLAGS) $(ARM_OBJECTS) $(ARM_ASM_OBJECTS) -lm -lgcc -o $@
	$(ARM_SIZE) $@

$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf
	$(ARM_OBJCOPY) -O ihex $< $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(ARM_OBJCOPY) -O binary $< $@

HOST_TEST := $(BUILD_DIR)/host_tests.exe
HOST_SOURCES := tests/host_tests.c Src/app/complementary_filter.c Src/app/pid_controller.c Src/app/state_machine.c

host-test test: $(HOST_TEST)
	./$(HOST_TEST)

$(HOST_TEST): $(HOST_SOURCES)
	@mkdir -p $(dir $@)
	$(HOST_CC) -std=c11 -Wall -Wextra -IInclude -IInclude/app -Icmsis \
		$(HOST_SOURCES) -lm -o $@

clean:
	rm -rf $(BUILD_DIR)
