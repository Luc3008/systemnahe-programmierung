#include "timer.h"

#define SYSTICK_BASE   0xE000E010
#define SYST_CSR       (*(volatile uint32_t*)(SYSTICK_BASE + 0x00))
#define SYST_RVR       (*(volatile uint32_t*)(SYSTICK_BASE + 0x04))
#define SYST_CVR       (*(volatile uint32_t*)(SYSTICK_BASE + 0x08))

static volatile uint32_t systick_ms = 0;

void SysTick_Handler(void) {
systick_ms++;
}

void timer_init(void) {
// 16MHz / 16000 = 1kHz (1ms)
SYST_RVR = 16000 - 1;
SYST_CVR = 0;
SYST_CSR = 0x07; // Enable, Interrupt, CPU Clock
}

uint32_t timer_get_ms(void) {
return systick_ms;
}

void timer_delay_ms(uint32_t ms) {
uint32_t start = systick_ms;
while((systick_ms - start) < ms);
}
