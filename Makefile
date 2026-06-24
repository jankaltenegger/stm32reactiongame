TARGET  = blink
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

SRCDIR   = src
BUILDDIR = build

CFLAGS  = -mcpu=cortex-m4 -mthumb -mfloat-abi=soft \
          -O0 -g3 -Wall -Wextra -ffreestanding -nostdlib -I$(SRCDIR)
LDFLAGS = -T linker.ld -nostdlib -Wl,--gc-sections

SRCS = $(wildcard $(SRCDIR)/*.c)

ELF = $(BUILDDIR)/$(TARGET).elf
BIN = $(BUILDDIR)/$(TARGET).bin

all: $(BIN)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(ELF): $(SRCS) linker.ld | $(BUILDDIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

flash: $(BIN)
	st-flash write $(BIN) 0x08000000

clean:
	rm -rf $(BUILDDIR)

debug: $(ELF)
	st-util &
	arm-none-eabi-gdb $(ELF) -ex "target extended-remote :4242" -ex "load"

.PHONY: all flash clean debug
