#include "uart.h"

int main(void) {
uart_init();

uart_puts("Press any key:\r\n");

while(1) {
// Blockierend warten
char c = uart_getc();

// Echo + Newline
uart_puts("You pressed: ");
uart_putc(c);
uart_puts("\r\n");

if(c == 'q') break;

uart_puts("Press any key:\r\n");
}

uart_puts("Done!\r\n");
while(1);
return 0;
}
