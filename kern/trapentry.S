// link these at the exception addresses
.section ".text.exception"
ldr pc,=hang
ldr pc,=_all_traps // undefined_handler
ldr pc,=_all_traps // swi_handler
ldr pc,=_all_traps // prefetch
ldr pc,=_all_traps // data_handler
ldr pc,=_all_traps // hyp
ldr pc,=_all_traps // irq
ldr pc,=_all_traps // fiq

// link the handlers in the body of the kernel
.section ".text"
//reset_handler:      .word hang 
//undefined_handler:  .word _all_traps 
//swi_handler:        .word _all_traps   // system calls
//prefetch_handler:   .word _all_traps 
//// data_handler:       .word _all_traps 
//hyp_handler:        .word _all_traps 
//irq_handler:        .word _all_traps 
//fiq_handler:        .word _all_traps 

hang: b hang

// handler for all exceptions
_all_traps:
    mrs r0, cpsr        // read cpsr into r0
    bic r0, r0, #0x1F   // prepare to set mode to supervisor
    orr r0, r0, #0x13
    mov r1, lr          // preserve lr across mode switch
    msr cpsr_c, r0      // switch to supervisor mode
    mov lr, r1          // restore lr
    add lr, lr, #4      // adjust lr so we skip pc that called exception

    // push registers onto stack to form trapframe
    push {r0-r12}       
    push {sp}
    push {lr}
    push {pc}
    push {pc} // doing this twice to fill space in the struct lul

    mov r0, sp    // set pointer to trapframe as argument to trap
    ldr pc, =trap // call trap
    // trap shouldn't return
    b hang

// code adapted from https://www.heyrick.co.uk/armwiki/Processor_modes
//_all_traps:
//    sub     lr, lr, #4         // calculate the return address
//    push    {lr}               // save it to IRQ stack
//    mrs     lr, spsr       // copy out the SPSR
//    push    {r0-r3, lr}        // save work registers and SPSR
//  
//    // Here would be some code to detect and clear the interrupt.
//    // It is necessary to do both as quite a few interrupting
//    // devices are read-sensitive; so you can't clear the interrupt
//    // and then go back and read the status later.
//  
//    msr     cpsr_c, #0x9F      // switch to SYS mode, IRQs disabled
//    push    {r0-r12, lr}       // save R14 and other necessary registers
//    //msr     cpsr_c, #0x1F      // stay in SYS mode, IRQs now enabled
//    mov     lr, pc
//    add     lr, lr, #4
//    ldr     pc, =trap_dispatch          // call your IRQ handler routine
//  
//    msr     cpsr_c, #0x9F      // staying in SYS mode, IRQs now disabled
//    pop     {r0-r12, lr}       // restore user mode registers
//    msr     cpsr_c, #0x92      // back to IRQ mode, IRQs now disabled
//    pop     {r0-r3, r14}       // restore IRQ regs and retrieve SPSR_irq
//    pop     {pc}               // return from the IRQ (restoring CPSR)
