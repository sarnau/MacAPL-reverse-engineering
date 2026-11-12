/* CODE 47 as one position-independent block: the entry branches first, then
   the code and its read-only data. There must be no writable data. */
ENTRY(_start)
SECTIONS
{
    . = BASE;
    .text : {
        *(.entry)
        *(.text .text.*)
        *(.rodata .rodata.*)
    }
    .data : { *(.data .data.* .bss .bss.* COMMON) }
    ASSERT(SIZEOF(.data) == 0, "CODE 47 must not have writable data")
    /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame) }
}
