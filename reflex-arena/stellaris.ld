ENTRY(Reset_Handler)

MEMORY {
FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

SECTIONS {
.isr_vector 0x00000000 : {
KEEP(*(.isr_vector))
} > FLASH

.text : {
. = ALIGN(4);
*(.text*)
*(.rodata*)
} > FLASH

.data : {
. = ALIGN(4);
*(.data*)
} > RAM AT > FLASH

.bss : {
. = ALIGN(4);
*(.bss*)
*(COMMON)
} > RAM
}
