PREFIX = arm-none-eabi

CC 			:= $(PREFIX)-gcc
AS 			:= $(PREFIX)-as
LD 			:= $(PREFIX)-ld
OBJDUMP 	:= $(PREFIX)-objdump
OBJCOPY 	:= $(PREFIX)-objcopy
GDB 		:= $(PREFIX)-gdb

CFLAGS 		:= -mcpu=cortex-m4 -mthumb -g -fno-builtin --specs=nano.specs # -nostdlib
LDFLAGS		:= -Tlinker.ld
TARGET 		:= main
# LIBS		:= -lc -lnosys
LIBS		:= 


all: $(TARGET).bin	

	
$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).elf: main.c syscalls.c sysmem.c startup.s
	$(CC) $(CFLAGS) $^ -Wl,$(LDFLAGS) $(LIBS) -o $@

clear:
	rm *.elf *.bin