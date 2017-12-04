ENTRY(_start)
 
SECTIONS
{
    /* Put exception handlers at correct vector */
    . = 0x0000;
    .exceptiontext : {
        KEEP(*(.text.exception))
    }

    /* Starts at LOADER_ADDR. */
    . = 0x8000;
    __start = .;
    .entrytext : {
        KEEP(*(.text.entry))
	}

    /* link the rest of the kernel at high address */
	. = . + 0xF0000000;
    PROVIDE(entry = .);	/* Define the 'entry' symbol to this value */
	.text : AT(code_start - 0xF0000000) {
        code_start = .;
		*(.text) 
	}
    . = ALIGN(4096); /* align to page size */
    PROVIDE(etext = .);	/* Define the 'etext' symbol to this value */

 
    __rodata_start = .;
    .rodata :
    {
        *(.rodata)
    }
    . = ALIGN(4096); /* align to page size */
    __rodata_end = .;
 
    __data_start = .;
    .data :
    {
        *(.data)
    }
    . = ALIGN(4096); /* align to page size */
    __data_end = .;
 	PROVIDE(edata = .);

    __bss_start = .;
    .bss :
    {
        bss = .;
        *(.bss)
    }
    . = ALIGN(4096); /* align to page size */
    __bss_end = .;
    __end = .;
    PROVIDE(end = .);
}