PREFIX = arm-none-eabi

CC 			:= $(PREFIX)-gcc
AS			:= $(PREFIX)-as
LD			:= $(PREFIX)-ld
OBJDUMP		:= $(PREFIX)-objdump
OBJCOPY 	:= $(PREFIX)-objcopy
GDB			:= $(PREFIX)-gdb

COMMON_DIR := ../common
CMSIS_CORE := ../common/cmsis/CMSIS/Core/Include
CMSIS_DEV  := ../common/cmsis-device-f4/Include
HAL	       := ../common/hal

CFLAGS		:= -mcpu=cortex-m4 -mthumb -g -fno-builtin --specs=nano.specs \
			-DSTM32F411xE \
			-I$(CMSIS_CORE) \
			-I$(CMSIS_DEV) \
			-I$(COMMON_DIR) \
			-I$(HAL)/inc
# CFLAGS += -Os

LDFLAGS		:= -Tlinker.ld
LIBS		:= 

TARGET		:= main

SRCS_C		:= $(wildcard *.c) $(wildcard $(HAL)/src/*.c)
SRCS_S		:= $(wildcard *.s)

OBJS := $(SRCS_S:.s=.o) $(SRCS_C:.c=.o)

all: $(TARGET).bin

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) $(OBJS) -Wl,$(LDFLAGS) $(LIBS) -o $@

%.o : %.s
	$(CC) $(CFLAGS) -c $< -o $@

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm *.elf *.bin *.o