#include "uart.h"

/*
 * CMSDK APB UART Treiber fuer MPS2-AN385 (QEMU)
 *
 * Register-Layout (CMSDK APB UART):
 *   DATA  (0x00): Sende-/Empfangsregister
 *   STATE (0x04): Bit 0 = TX buffer full, Bit 1 = RX buffer full
 *   CTRL  (0x08): Bit 0 = TX enable, Bit 1 = RX enable
 */

#define UART0_BASE 0x40004000
#define UART_DATA  (*(volatile uint32_t *)(UART0_BASE + 0x000))
#define UART_STATE (*(volatile uint32_t *)(UART0_BASE + 0x004))
#define UART_CTRL  (*(volatile uint32_t *)(UART0_BASE + 0x008))

void uart_init(void)
{
    /* TX und RX aktivieren */
    UART_CTRL = 0x03;
}

void uart_putc(char c)
{
    /* Warte bis TX-Buffer nicht voll (Bit 0 = TX full) */
    while (UART_STATE & (1 << 0));
    UART_DATA = c;
}

void uart_puts(const char *str)
{
    while (*str) {
        uart_putc(*str++);
    }
}

bool uart_has_data(void)
{
    /* Bit 1 = RX buffer full -> Daten verfuegbar wenn gesetzt */
    return (UART_STATE & (1 << 1)) != 0;
}

char uart_getc(void)
{
    /* Warte auf eingehendes Zeichen */
    while (!uart_has_data());
    return (char)(UART_DATA & 0xFF);
}
