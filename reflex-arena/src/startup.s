.syntax unified
.cpu cortex-m3
.thumb

.global Reset_Handler

.section .isr_vector, "a", %progbits
vector_table:
.word 0x20010000        /* 0: Initial Stack Pointer */
.word Reset_Handler     /* 1: Reset */
.word Default_Handler   /* 2: NMI */
.word Default_Handler   /* 3: HardFault */
.word Default_Handler   /* 4: MemManage */
.word Default_Handler   /* 5: BusFault */
.word Default_Handler   /* 6: UsageFault */
.word 0                 /* 7: Reserved */
.word 0                 /* 8: Reserved */
.word 0                 /* 9: Reserved */
.word 0                 /* 10: Reserved */
.word Default_Handler   /* 11: SVCall */
.word Default_Handler   /* 12: Debug Monitor */
.word 0                 /* 13: Reserved */
.word Default_Handler   /* 14: PendSV */
.word SysTick_Handler   /* 15: SysTick */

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

.weak Default_Handler
.type Default_Handler, %function
Default_Handler:
b Default_Handler
