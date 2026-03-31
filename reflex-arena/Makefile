CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

# Target: MPS2-AN385 (Cortex-M3, CMSDK APB UART, 25 MHz SysTick)
CFLAGS  = -mcpu=cortex-m3 -mthumb -O0 -g -Iinclude
LDFLAGS = -mcpu=cortex-m3 -mthumb -nostdlib -T stellaris.ld

# Quellen: MPS2-UART und MPS2-Timer fuer QEMU-Target
SRCS_C = src/main.c src/uart_mps2.c src/timer_mps2.c src/rng.c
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
	qemu-system-arm -M mps2-an385 -kernel $< -nographic -serial mon:stdio -monitor none

clean:
	rm -f build/*.o build/*.elf build/*.bin

.PHONY: all run clean
