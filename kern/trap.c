#include <inc/mmu.h>
#include <inc/arm.h>
#include <inc/assert.h>

#include <kern/pmap.h>
#include <kern/trap.h>
#include <kern/console.h>
#include <kern/monitor.h>
// #include <kern/env.h>
// #include <kern/syscall.h>
// #include <kern/sched.h>
// #include <kern/kclock.h>
// #include <kern/picirq.h>
// #include <kern/cpu.h>
// #include <kern/spinlock.h>

// static struct Taskstate ts;

/* For debugging, so print_trapframe can distinguish between printing
 * a saved trapframe and printing the current trapframe and print some
 * additional information in the latter case.
 */
static struct Trapframe *last_tf;


static const char *trapname(int trapno)
{
	static const char * const excnames[] = {
		"Divide error",
		"Debug",
		"Non-Maskable Interrupt",
		"Breakpoint",
		"Overflow",
		"BOUND Range Exceeded",
		"Invalid Opcode",
		"Device Not Available",
		"Double Fault",
		"Coprocessor Segment Overrun",
		"Invalid TSS",
		"Segment Not Present",
		"Stack Fault",
		"General Protection",
		"Page Fault",
		"(unknown trap)",
		"x87 FPU Floating-Point Error",
		"Alignment Check",
		"Machine-Check",
		"SIMD Floating-Point Exception"
	};

	if (trapno < ARRAY_SIZE(excnames))
		return excnames[trapno];
	if (trapno == T_SYSCALL)
		return "System call";
	if (trapno >= IRQ_OFFSET && trapno < IRQ_OFFSET + 16)
		return "Hardware Interrupt";
	return "(unknown trap)";
}

void
print_trapframe(struct Trapframe *tf)
{
	// cprintf("TRAP frame at %p from CPU %d\n", tf, cpunum());
	cprintf("TRAP frame at %p\n", tf);
	print_regs(tf->tf_regs);
	cprintf("   sp   0x%08x\n", tf->tf_sp);
	//cprintf("  trap 0x%08x %s\n", tf->tf_trapno, trapname(tf->tf_trapno));
	// If this trap was a page fault that just happened
	// (so %cr2 is meaningful), print the faulting linear address.
	// if (tf == last_tf && tf->tf_trapno == T_PGFLT)
	// 	cprintf("  cr2  0x%08x\n", rcr2());
	// cprintf("  err  0x%08x", tf->tf_err);
	// For page faults, print decoded fault error code:
	// U/K=fault occurred in user/kernel mode
	// W/R=a write/read caused the fault
	// PR=a protection violation caused the fault (NP=page not present).
	// if (tf->tf_trapno == T_PGFLT)
	// 	cprintf(" [%s, %s, %s]\n",
	// 		tf->tf_err & 4 ? "user" : "kernel",
	// 		tf->tf_err & 2 ? "write" : "read",
	// 		tf->tf_err & 1 ? "protection" : "not-present");
	// else
	// 	cprintf("\n");
	cprintf("   pc   0x%08x\n", tf->tf_pc);
	cprintf("   lr   0x%08x\n", tf->tf_lr);
	// cprintf("  cpsr 0x%08x\n", tf->tf_cpsr);
	// if ((tf->tf_cs & 3) != 0) {
	// 	cprintf("  esp  0x%08x\n", tf->tf_esp);
	// 	cprintf("  ss   0x----%04x\n", tf->tf_ss);
	// }
}

void
print_regs(uint32_t regs[12])
{
    int i;
    for (i = 0; i<12; i++) {
        // there's prob a way to do this with printf
        if (i < 10)
	        cprintf("   r%d   0x%08x\n", i, regs[i]);
        else
	        cprintf("   r%d  0x%08x\n", i, regs[i]);
    }
}

/* 
static void
trap_dispatch(struct Trapframe *tf)
{
	// Handle processor exceptions.

	// Handle spurious interrupts
	// The hardware sometimes raises these because of noise on the
	// IRQ line or other reasons. We don't care.
	if (tf->tf_trapno == IRQ_OFFSET + IRQ_SPURIOUS) {
		cprintf("Spurious interrupt on irq 7\n");
		print_trapframe(tf);
		return;
	}

	switch (tf->tf_trapno) {
		case T_PGFLT:
			page_fault_handler(tf); 
			break; 
		case T_BRKPT:
		case T_DEBUG:
			monitor(tf); 
			break;
		case IRQ_OFFSET + IRQ_TIMER:
			lapic_eoi();
			sched_yield();
			break;
		case IRQ_OFFSET + IRQ_KBD:
			kbd_intr();
			break;
		case IRQ_OFFSET + IRQ_SERIAL:
			serial_intr();
			break;
		case T_SYSCALL: 
			curenv->env_tf.tf_regs.reg_eax = 
				syscall(
						tf->tf_regs.reg_eax,
						tf->tf_regs.reg_edx,
						tf->tf_regs.reg_ecx, 
						tf->tf_regs.reg_ebx,
						tf->tf_regs.reg_edi,
						tf->tf_regs.reg_esi);
			break;
		default:
			// Unexpected trap: The user process or the kernel has a bug.
			print_trapframe(tf);
			if (tf->tf_cs == GD_KT)
				panic("unhandled trap in kernel");
			else {
				env_destroy(curenv);
				return;
			}
	}

}
*/

void
trap(struct Trapframe *tf)
{
	// The environment may have set DF and some versions
	// of GCC rely on DF being clear
	// asm volatile("cld" ::: "cc");

	// Halt the CPU if some other CPU has called panic()
	// extern char *panicstr;
	// if (panicstr)
 //        asm volatile("hlt");
 //        
    
    // print_trapframe(tf);
    cprintf("it's a trap!\n");

	// Re-acqurie the big kernel lock if we were halted in
	// sched_yield()
	// if (xchg(&thiscpu->cpu_status, CPU_STARTED) == CPU_HALTED)
	// 	lock_kernel();
	// // Check that interrupts are disabled.  If this assertion
	// // fails, DO NOT be tempted to fix it by inserting a "cli" in
	// // the interrupt path.
	// assert(!(read_eflags() & FL_IF));

	// if ((tf->tf_cs & 3) == 3) {
	// 	// Trapped from user mode.
	// 	// Acquire the big kernel lock before doing any
	// 	// serious kernel work.
	// 	// LAB 4: Your code here.
	// 	assert(curenv);
	// 	
	// 	lock_kernel(); 

	// 	// Garbage collect if current enviroment is a zombie
	// 	if (curenv->env_status == ENV_DYING) {
	// 		env_free(curenv);
	// 		curenv = NULL;
	// 		sched_yield();
	// 	}

	// 	// Copy trap frame (which is currently on the stack)
	// 	// into 'curenv->env_tf', so that running the environment
	// 	// will restart at the trap point.
	// 	curenv->env_tf = *tf;
	// 	// The trapframe on the stack should be ignored from here on.
	// 	tf = &curenv->env_tf;
	// }

	// Record that tf is the last real trapframe so
	// print_trapframe can print some additional information.
	last_tf = tf;

	// Dispatch based on what type of trap occurred
	// trap_dispatch(tf);

	// If we made it to this point, then no other environment was
	// scheduled, so we should return to the current environment
	// if doing so makes sense.
	// if (curenv && curenv->env_status == ENV_RUNNING)
	// 	env_run(curenv);
	// else
    // 	sched_yield();
    return;
}

/* 
void
page_fault_handler(struct Trapframe *tf)
{
	uint32_t fault_va;

	// Read processor's CR2 register to find the faulting address
	fault_va = rcr2();

	// Handle kernel-mode page faults.

	// LAB 3: Your code here.
	if (tf->tf_cs == GD_KT) {
		print_trapframe(tf);
		panic("page fault in kernel");
	}

	// We've already handled kernel-mode exceptions, so if we get here,
	// the page fault happened in user mode.

	// Call the environment's page fault upcall, if one exists.  Set up a
	// page fault stack frame on the user exception stack (below
	// UXSTACKTOP), then branch to curenv->env_pgfault_upcall.
	//
	// The page fault upcall might cause another page fault, in which case
	// we branch to the page fault upcall recursively, pushing another
	// page fault stack frame on top of the user exception stack.
	//
	// It is convenient for our code which returns from a page fault
	// (lib/pfentry.S) to have one word of scratch space at the top of the
	// trap-time stack; it allows us to more easily restore the eip/esp. In
	// the non-recursive case, we don't have to worry about this because
	// the top of the regular user stack is free.  In the recursive case,
	// this means we have to leave an extra word between the current top of
	// the exception stack and the new stack frame because the exception
	// stack _is_ the trap-time stack.
	//
	// If there's no page fault upcall, the environment didn't allocate a
	// page for its exception stack or can't write to it, or the exception
	// stack overflows, then destroy the environment that caused the fault.
	// Note that the grade script assumes you will first check for the page
	// fault upcall and print the "user fault va" message below if there is
	// none.  The remaining three checks can be combined into a single test.
	//
	// Hints:
	//   user_mem_assert() and env_run() are useful here.
	//   To change what the user environment runs, modify 'curenv->env_tf'
	//   (the 'tf' variable points at 'curenv->env_tf').

	// LAB 4: Your code here.

	if (!curenv->env_pgfault_upcall) {
		// Destroy the environment that caused the fault.
		cprintf("[%08x] user fault va %08x ip %08x\n",
			curenv->env_id, fault_va, tf->tf_eip);
		print_trapframe(tf);
		env_destroy(curenv);
	}
	else {
		uint32_t *uxesp; 
		if (!(UXSTACKTOP-PGSIZE <= tf->tf_esp && tf->tf_esp <= UXSTACKTOP-1)) 
			uxesp = (uint32_t *) UXSTACKTOP;
		else
			uxesp = ((uint32_t *) tf->tf_esp) - 1; // leave room for recursive calls
	
		void *future_uxesp = (void *) (uxesp - 13); 
		size_t len = UXSTACKTOP - (uint32_t) future_uxesp;
		static int c = 0;

		user_mem_assert(curenv, future_uxesp, len, PTE_W);

		// construct user trapframe 
		uxesp--;
		*uxesp = tf->tf_esp;
		uxesp--;
		*uxesp = tf->tf_eflags;
		uxesp--;
		*uxesp = tf->tf_eip;
		uxesp--;
		*uxesp = tf->tf_regs.reg_eax;
		uxesp--;
		*uxesp = tf->tf_regs.reg_ecx;
		uxesp--;
		*uxesp = tf->tf_regs.reg_edx;
		uxesp--;
		*uxesp = tf->tf_regs.reg_ebx;
		uxesp--;
		*uxesp = tf->tf_regs.reg_oesp;
		uxesp--;
		*uxesp = tf->tf_regs.reg_ebp;
		uxesp--;
		*uxesp = tf->tf_regs.reg_esi;
		uxesp--;
		*uxesp = tf->tf_regs.reg_edi;
		uxesp--;
		*uxesp = tf->tf_trapno;
		uxesp--;
		*uxesp = (uint32_t) fault_va; 

		curenv->env_tf.tf_eip = (uint32_t) curenv->env_pgfault_upcall;
		curenv->env_tf.tf_esp = (uint32_t) uxesp; 
		env_run(curenv); 
	}
}
*/