.syntax unified
.cpu cortex-m4
.thumb

.global Reset_Handler
.global SysTick_Handler

.section .isr_vector, "a", %progbits
vector_table:
.word 0x20010000        /* Initial Stack Pointer */
.word Reset_Handler     /* Reset Handler */
.word 0                 /* NMI */
.word 0                 /* HardFault */
.word 0, 0, 0, 0, 0, 0, 0  /* Reserved */
.word 0                 /* SVCall */
.word 0, 0              /* Reserved */
.word 0                 /* PendSV */
.word SysTick_Handler   /* SysTick */

.section .text
.type Reset_Handler, %function
Reset_Handler:
ldr sp, =0x20010000
bl main
halt:
b halt

.weak SysTick_Handler
.type SysTick_Handler, %function
SysTick_Handler:
bx lr
