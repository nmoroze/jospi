// link these at the exception addresses
.section ".text.exception"
ldr pc,=reset_handler
ldr pc,=undefined_handler
ldr pc,=swi_handler
ldr pc,=prefetch_handler
ldr pc,=data_handler
ldr pc,=hyp_handler
ldr pc,=irq_handler
ldr pc,=fiq_handler

// link the handlers in the body of the kernel
.section ".text"
reset_handler:      .word hang 
undefined_handler:  .word hang
swi_handler:        .word hang 
prefetch_handler:   .word hang
data_handler:       .word hang
hyp_handler:        .word hang
irq_handler:        .word hang 
fiq_handler:        .word hang

hang: b hang