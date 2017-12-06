/* See COPYRIGHT for copyright information. */

#include <inc/assert.h>
#include <inc/trap.h>

#include <kern/picirq.h>

static bool didinit;

/* Initialize the 8259A interrupt controllers. */
void
pic_init(void)
{
    asm volatile(
        "mrs r0,cpsr     \t\n\
         bic r0,r0,#0x80 \t\n\
         msr cpsr_c,r0   \t\n");
}

void
irq_setmask_8259A(uint16_t mask)
{
    if (!didinit)
        return;
    return;
}
