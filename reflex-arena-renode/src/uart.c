#include "uart.h"

// Stellaris UART0 Registers
#define UART0_BASE      0x4000C000
#define UART0_DR        (*(volatile uint32_t*)(UART0_BASE + 0x000))
#define UART0_FR        (*(volatile uint32_t*)(UART0_BASE + 0x018))
#define UART0_IBRD      (*(volatile uint32_t*)(UART0_BASE + 0x024))
#define UART0_FBRD      (*(volatile uint32_t*)(UART0_BASE + 0x028))
#define UART0_LCRH      (*(volatile uint32_t*)(UART0_BASE + 0x02C))
#define UART0_CTL       (*(volatile uint32_t*)(UART0_BASE + 0x030))

// System Control
#define SYSCTL_RCGC1    (*(volatile uint32_t*)0x400FE104)

void uart_init(void) {
// Enable UART0 clock
SYSCTL_RCGC1 |= (1 << 0);

// Disable UART
UART0_CTL = 0;

// Set baud rate (115200 @ 16MHz)
// BRD = 16MHz / (16 * 115200) = 8.68
UART0_IBRD = 8;
UART0_FBRD = 44; // .68 * 64 = 43.5 ≈ 44

// 8-N-1, Enable FIFO
UART0_LCRH = (0x3 << 5) | (1 << 4); // 8 bits, FIFO enable

// Enable UART, TX, RX
UART0_CTL = (1 << 0) | (1 << 8) | (1 << 9);
}

void uart_putc(char c) {
// Wait until TX FIFO not full
while(UART0_FR & (1 << 5));
UART0_DR = c;
}

void uart_puts(const char* str) {
while(*str) {
uart_putc(*str++);
}
}

bool uart_has_data(void) {
// RX FIFO not empty
return !(UART0_FR & (1 << 4));
}

char uart_getc(void) {
// Wait for data
while(UART0_FR & (1 << 4));
return (char)(UART0_DR & 0xFF);
}
