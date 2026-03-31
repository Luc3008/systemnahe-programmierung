.syntax unified
.cpu cortex-m4
.thumb

.global Reset_Handler

.section .isr_vector, "a", %progbits
vector_table:
.word 0x20010000        /* Stack für QEMU */
.word Reset_Handler

.section .text
.type Reset_Handler, %function
Reset_Handler:
ldr sp, =0x20010000
bl main
halt:
b halt
