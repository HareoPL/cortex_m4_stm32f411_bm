MEMORY
{
    FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 512K
    RAM (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_Min_Stack_Size = 0x400;
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS /* kolejnosc ma znaczenie, do flash bedzie wgrywane po kolei czyli isr_vector bedzie na pierwszych bajtach. */
{
    .isr_vector : 
    {
        KEEP(*(.isr_vector)) /* KEEP - slowo kluczowe powstrzymuje optymalizacje linkera. *(.isr_vector) - maja w tym bloku byc scalon wszystkie funkcje z .isr_vector  */
    } > FLASH /* wrzuc to do pamieci flash */

    .text : /* KONIECZNIE spacja przed dwukropkiem*/
    {
        /* bez keep, nie chcemy aby nie uzywane funkcje zostaly zapisane do flash  */
        *(.text*) /* dodatkowa gwiazdka na koncu przy tekst mowi ze wszystko co .text.abc idzie tutaj.  */
    } > FLASH

    _sidata = LOADADDR(.data);
    .data : 
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } >RAM AT> FLASH

    .bss : 
    {
        _sbss = .;
        __bss_start__ = _sbss;
        . = ALIGN(4);
        *(.bss*)
        . = ALIGN(4);
        _ebss = .;
        __bss_end__ = _ebss;
    } > RAM

    . = ALIGN(8);
    end = .;
    _end = .;
    _end_ = .;
    __end__ = .;


}