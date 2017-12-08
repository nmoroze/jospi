#ifndef JOS_INC_TRAP_H
#define JOS_INC_TRAP_H

// Hardware IRQ numbers. We receive these as (IRQ_OFFSET+IRQ_WHATEVER)
#define IRQ_TIMER        0
#define IRQ_KBD          1
#define IRQ_SERIAL       4
#define IRQ_SPURIOUS     7
#define IRQ_IDE         14
#define IRQ_ERROR       19

// Identifier for each exception type
// Taken from vector addresses, but can be arbitrary
#define EX_UNDEFINED   0x4
#define EX_SWI  	   0x8
#define EX_PREFETCH    0xc
#define EX_DATA        0x10
#define EX_IRQ         0x18
#define EX_FIQ         0x1c

#ifndef __ASSEMBLER__

#include <inc/types.h>

struct Trapframe {
	// uint32_t tf_cpsr;
	// uint32_t tf_lr;
	uint32_t tf_pc;
	uint32_t tf_exceptno;
	uint32_t tf_regs[13];
} __attribute__((packed));

// struct UTrapframe {
// 	/* information about the fault */
// 	uint32_t utf_fault_va;	/* va for T_PGFLT, 0 otherwise */
// 	uint32_t utf_err;
// 	/* trap-time return state */
// 	struct PushRegs utf_regs;
// 	uintptr_t utf_eip;
// 	uint32_t utf_eflags;
// 	/* the trap-time stack to return to */
// 	uintptr_t utf_esp;
// } __attribute__((packed));

#endif /* !__ASSEMBLER__ */

#endif /* !JOS_INC_TRAP_H */
