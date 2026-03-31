#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdbool.h>

void uart_init(void);
void uart_putc(char c);
void uart_puts(const char* str);
bool uart_has_data(void);
char uart_getc(void);

#endif
