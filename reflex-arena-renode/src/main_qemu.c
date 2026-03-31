// UART für mps2-an385 Board
#define UART0_BASE 0x40004000
#define UART_DATA  (*(volatile unsigned int*)(UART0_BASE + 0x000))
#define UART_STATE (*(volatile unsigned int*)(UART0_BASE + 0x004))
#define UART_CTRL  (*(volatile unsigned int*)(UART0_BASE + 0x008))

void uart_init(void) {
// UART enable: TX enable = bit 0
UART_CTRL = 0x01;
}

void uart_putc(char c) {
// Warte bis TX bereit
while(UART_STATE & (1 << 5)); // TX full bit
UART_DATA = c;
}

void uart_puts(const char* str) {
while(*str) {
uart_putc(*str++);
}
}

int main(void) {
uart_init();

uart_puts("Hello from QEMU!\r\n");
uart_puts("UART is working!\r\n");

while(1) {
// Loop
}

return 0;
}
