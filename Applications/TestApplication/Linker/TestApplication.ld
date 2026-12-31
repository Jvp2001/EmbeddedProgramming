ENTRY(Reset_Handler)
EXTERN(GlobalVectorTable)
LD_MinStackSize = DEFINED(LD_MinStackSize) ? LD_MinStackSize : 4K;
LD_StackTop = ORIGIN(RAM) + LENGTH(RAM);
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 2M
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K  /* DTCM */
}

/*
 * Vector table. Keep this as the first section in FLASH.
 *
 * VTOR needs the table aligned to its size rounded up to a power of two.
 * STM32H753: 166 entries x 4 bytes = 664 bytes, so 1024.
 *
 * ALIGN(1024) changes nothing while FLASH starts on a 1024-byte boundary
 * (e.g. 0x08000000 or 0x08020000). It guards layouts where it does not,
 * such as a 512-byte image header before the app. The table then moves up,
 * so the bootloader must use its real address (LD_VectorTable in the app's
 * map file), not the start of the app's region.
 */
SECTIONS
{
    .isr_vector :
    {
        . = ALIGN(1024); /* Where the table starts. */
        LD_VectorTable = .;
        KEEP(*(.isr_vector))
        . = ALIGN(4);         /* Where the section ends (optional, but kept for consistency). */

    } > FLASH
    ASSERT(SIZEOF(.isr_vector) > 0, "Vector table is missing")

    .text :
    {
        . = ALIGN(4);
        *(.text .text*)
        *(.glue_7 .glue_7t)
        KEEP(*(.init))
        KEEP(*(.fini))
        . = ALIGN(4);
    } > FLASH

    .rodata :
    {
        . = ALIGN(4);
        *(.rodata .rodata*)
        . = ALIGN(4);
    } > FLASH

    .ARM.extab :
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > FLASH

    .ARM.exidx :
    {
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
    } > FLASH

    .init_array :
    {
        . = ALIGN(4);
        InitArrayStart = .;
        KEEP(*(.preinit_array*))
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*)))
        KEEP(*(.init_array))
        InitArrayEnd = .;
    } > FLASH

    .fini_array :
    {
        . = ALIGN(4);
        KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*)))
        KEEP(*(.fini_array))
    } > FLASH

    .data :
    {
        . = ALIGN(4);
        LD_DataStart = .;
        *(.data .data*)
        . = ALIGN(4);
        LD_DataEnd = .;
    } > RAM AT > FLASH

    LD_DataLoad = LOADADDR(.data);

    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        LD_BssStart = .;
        *(.bss .bss*)
        *(COMMON)
        . = ALIGN(4);
        LD_BssEnd = .;
    } > RAM

    . = ALIGN(8);
    PROVIDE(end = .);
    PROVIDE(_end = .);

    ASSERT(. + LD_MinStackSize <= LD_StackTop, "Not enough RAM left for the stack")
}


/*INCLUDE STM32H753.ld*/