/* See COPYRIGHT for copyright information. */

#include <inc/mmu.h>
#include <inc/memlayout.h>
#include <inc/trap.h>

#include <kern/picirq.h>


###################################################################
# exceptions/interrupts
###################################################################

/* TRAPHANDLER defines a globally-visible function for handling a trap.
 * It pushes a trap number onto the stack, then jumps to _alltraps.
 * Use TRAPHANDLER for traps where the CPU automatically pushes an error code.
 *
 * You shouldn't call a TRAPHANDLER function from C, but you may
 * need to _declare_ one in C (for instance, to get a function pointer
 * during IDT setup).  You can declare the function with
 *   void NAME();
 * where NAME is the argument passed to TRAPHANDLER.
 */
#define TRAPHANDLER(name, num)						\
	.globl name;		/* define global symbol for 'name' */	\
	.type name, @function;	/* symbol type is function */		\
	.align 2;		/* align function definition */		\
	name:			/* function starts here */		\
	pushl $(num);							\
	jmp _alltraps

/* Use TRAPHANDLER_NOEC for traps where the CPU doesn't push an error code.
 * It pushes a 0 in place of the error code, so the trap frame has the same
 * format in either case.
 */
#define TRAPHANDLER_NOEC(name, num)					\
	.globl name;							\
	.type name, @function;						\
	.align 2;							\
	name:								\
	pushl $0;							\
	pushl $(num);							\
	jmp _alltraps

.text

/*
 * Lab 3: Your code here for generating entry points for the different traps.
 */
TRAPHANDLER_NOEC(TRAP_DIVIDE    ,0)	// divide error
TRAPHANDLER_NOEC(TRAP_DEBUG     ,1)	// debug exception
TRAPHANDLER_NOEC(TRAP_NMI       ,2)	// non-maskable interrupt
TRAPHANDLER_NOEC(TRAP_BRKPT     ,3)	// breakpoint
TRAPHANDLER_NOEC(TRAP_OFLOW     ,4)	// overflow
TRAPHANDLER_NOEC(TRAP_BOUND     ,5)	// bounds check
TRAPHANDLER_NOEC(TRAP_ILLOP     ,6)	// illegal opcode
TRAPHANDLER_NOEC(TRAP_DEVICE    ,7)	// device not available
TRAPHANDLER(TRAP_DBLFLT    		  ,8)	// double fault
TRAPHANDLER(TRAP_TSS       		  ,10)	// invalid task switch segment
TRAPHANDLER(TRAP_SEGNP     		  ,11)	// segment not present
TRAPHANDLER(TRAP_STACK     		  ,12)	// stack exception
TRAPHANDLER(TRAP_GPFLT     		  ,13)	// general protection fault
TRAPHANDLER(TRAP_PGFLT     		  ,14)	// page fault
TRAPHANDLER_NOEC(TRAP_FPERR     ,16)	// floating point error

TRAPHANDLER_NOEC(I_TIMER,    IRQ_OFFSET + IRQ_TIMER);
TRAPHANDLER_NOEC(I_KBD,      IRQ_OFFSET + IRQ_KBD);  		
TRAPHANDLER_NOEC(I_SERIAL,   IRQ_OFFSET + IRQ_SERIAL);
TRAPHANDLER_NOEC(I_SPURIOUS, IRQ_OFFSET + IRQ_SPURIOUS);
TRAPHANDLER_NOEC(I_IDE,      IRQ_OFFSET + IRQ_IDE);
TRAPHANDLER_NOEC(I_ERROR,    IRQ_OFFSET + IRQ_ERROR);

TRAPHANDLER_NOEC(TRAP_SYSCALL   ,48)  // system calls 

/*
 * Lab 3: Your code here for _alltraps
 */
_alltraps:
	pushl %ds
	pushl %es 
	pushal

	movw $(GD_KD), %ax
	movw %ax, %ds
	movw %ax, %es

	pushl %esp 
	call trap
