PREFIX = arm-none-eabi

CC 			:= $(PREFIX)-gcc
AS 			:= $(PREFIX)-as
LD 			:= $(PREFIX)-ld
OBJDUMP 	:= $(PREFIX)-objdump
OBJCOPY 	:= $(PREFIX)-objcopy
GDB 		:= $(PREFIX)-gdb

COMMON_DIR := ../common
CMSIS_CORE := ../common/cmsis/CMSIS/Core/Include
CMSIS_DEV  := ../common/cmsis-device-f4/Include

CFLAGS 		:= -mcpu=cortex-m4 -mthumb -g -fno-builtin --specs=nano.specs  # -nostdlib
CFLAGS 		+= -DSTM32F411xE \
			-I$(CMSIS_CORE) \
			-I$(CMSIS_DEV) \
			-I$(COMMON_DIR)

LDFLAGS		:= -Tlinker.ld
TARGET 		:= main
# LIBS		:= -lc -lnosys
LIBS		:= 

SRCS_C		:= $(wildcard *.c)
SRCS_S		:= $(wildcard *.s)

OBJS		:= $(SRCS_S:.s=.o) $(SRCS_C:.c=.o)
all: $(TARGET).bin	
	
$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) $(OBJS) -Wl,$(LDFLAGS) $(LIBS) -o $@

%.o : %.s
	$(CC) $(CFLAGS) -c $< -o $@
# -c pojedyncze pliki obiektowe .o

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

clear:
	rm *.elf *.bin *.o