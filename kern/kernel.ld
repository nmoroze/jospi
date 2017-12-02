ENTRY(_start)
 
SECTIONS
{
    /* Starts at LOADER_ADDR. */
    . = 0x8000;
    __start = .;
    .entrytext : {
        KEEP(*(.text.entry))
	}

    /* link the rest of the kernel at high address */
	. = . + 0xF0000000;

	.text : AT(code_start - 0xF0000000) {
        code_start = .;
		*(.text) 
	}
    . = ALIGN(4096); /* align to page size */
 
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
 
    __bss_start = .;
    .bss :
    {
        bss = .;
        *(.bss)
    }
    . = ALIGN(4096); /* align to page size */
    __bss_end = .;
    __end = .;
}