
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 256K
    RAM (rwx)  : ORIGIN = 0x20000000, LENGTH = 64K
}

SECTIONS
{
    /* Секция кода и констант во FLASH */
    .text :
    {
        . = ALIGN(4);
        _start_text = .;
        KEEP(*(.isr_vector))    
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
        . = ALIGN(4);
        _end_text = .;
    } > FLASH

    /* Секция инициализированных данных в RAM */
    .data :
    {
        . = ALIGN(4);
        _start_data = .;
        *(.data)
        *(.data.*)
        . = ALIGN(4);
        _end_data = .;
    } > RAM AT > FLASH

    /* Адрес во FLASH, откуда startup будет копировать данные в RAM */
    _start_data_load = LOADADDR(.data);

    /* Секция неинициализированных данных в RAM */
    .bss :
    {
        . = ALIGN(4);
        _start_bss = .;
        *(.bss)
        *(.bss.*)
        *(COMMON) 
        . = ALIGN(4);
        _end_bss = .;
    } > RAM

    /* Секция стека */
    .stack :
    {
        . = ALIGN(8);               /* Стек по стандарту ARM AAPCS должен быть выровнен по 8 байт */
        _stack_end = .;
        _Min_Stack_Size = 0x1000;   /* Выделяем 4 КБ под стек */
        . = . + _Min_Stack_Size;
        . = ALIGN(8);
    } > RAM
}

_estack = ORIGIN(RAM) + LENGTH(RAM);

