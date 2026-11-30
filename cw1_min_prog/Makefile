PREFIX = arm-none-eabi

CC 			:= $(PREFIX)-gcc
AS 			:= $(PREFIX)-as
LD 			:= $(PREFIX)-ld
OBJDUMP 	:= $(PREFIX)-objdump
OBJCOPY 	:= $(PREFIX)-objcopy
GDB 		:= $(PREFIX)-gdb

CFLAGS 		:= -mcpu=cortex-m4 -mthumb -nostdlib -g
LDFLAGS		:= -Tlinker.ld
TARGET 		:= main

all: $(TARGET).bin	

	
$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).elf: startup.s linker.ld
	$(CC) $(CFLAGS) -Wl,$(LDFLAGS) $< -o $@

clear:
	rm *.elf *.bin