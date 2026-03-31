CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

# Target: Stellaris LM3S (Cortex-M3, PL011 UART, 16 MHz SysTick) fuer Renode
CFLAGS  = -mcpu=cortex-m3 -mthumb -O0 -g -Iinclude
LDFLAGS = -mcpu=cortex-m3 -mthumb -nostdlib -T stellaris.ld

# Quellen: Stellaris-UART und SysTick-Timer fuer Renode-Target
SRCS_C = src/main.c src/uart.c src/timer.c src/rng.c
SRCS_S = src/startup.s
OBJS   = $(SRCS_C:.c=.o) $(SRCS_S:.s=.o)
OBJS  := $(patsubst src/%,build/%,$(OBJS))

all: build/reflex_arena.elf

build/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: src/%.s
	$(CC) $(CFLAGS) -c $< -o $@

build/reflex_arena.elf: $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@

run: build/reflex_arena.elf
	renode renode/run.resc

clean:
	rm -f build/*.o build/*.elf build/*.bin

.PHONY: all run clean
