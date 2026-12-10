TARGET    = main
BUILD_DIR = .build
PORT      = COM10       # Windows: COM3, etc.

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CPU    = -mcpu=cortex-m3 -mthumb
CFLAGS = $(CPU) -Os -g -Wall -ffreestanding \
         -ffunction-sections -fdata-sections
LDFLAGS = $(CPU) -T linker.ld -nostartfiles -nostdlib \
          -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(TARGET).map

all: $(BUILD_DIR)/$(TARGET).bin

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/$(TARGET).elf: main.c linker.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) main.c $(LDFLAGS) -o $@
	$(SIZE) $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

flash: $(BUILD_DIR)/$(TARGET).bin
	stm32flash -b 57600 -w $< -v -g 0x08000000 $(PORT)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all flash clean