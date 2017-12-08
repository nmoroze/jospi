#include <inc/trap.h>

// link these at the exception addresses
.section ".text.exception"
b _start       // reset handler
ldr pc,=hang       // undefined handler
ldr pc,=_swi_handler // swi handler
ldr pc,=_prefetch_handler // prefetch abort handler
ldr pc,=_data_handler // data abort handler
ldr pc,=hang       // hyp handler
ldr pc,=_irq_handler // irq handler
ldr pc,=hang       // fiq handler 

// link the handlers in the body of the kernel
.section ".text"

hang: b hang

_swi_handler:
    push {r0-r12} // push trap frame onto stack
    mov r1, #EX_SWI 
    push {r1}
    b _all_traps

_prefetch_handler:    
    push {r0-r12} // push trap frame onto stack
    mov r1, #EX_PREFETCH
    push {r1}
    b _all_traps

_data_handler:
    push {r0-r12} // push trap frame onto stack
    mov r1, #EX_DATA 
    push {r1}
    b _all_traps

_irq_handler:
    push {r0-r12} // push trap frame onto stack
    mov r1, #EX_IRQ
    push {r1}
    b _all_traps

// handler for all exceptions
_all_traps:
    push {lr}
    mov r0, sp    // pass pointer to trap frame to trap()
    
    // switch to svc mode
    mrs r1, cpsr        
    bic r1, r1, #0x1F   
    orr r1, r1, #0x13   
    msr cpsr_c, r1      

    ldr pc, =trap // call trap
    
    // trap shouldn't return
    b hang

.global env_pop_tf
env_pop_tf:
    // switch to user mode 
    mrs r1, cpsr          
    bic r1, r1, #0x1F     
    orr r1, r1, #0x10     
    msr spsr, r1 // prepared to context switch on movs         

    ldmia r0!, {lr}
    ldmia r0!, {r12}
    ldmia r0, {r0-r12}^
    movs pc, lr