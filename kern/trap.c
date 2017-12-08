#include <inc/mmu.h>
#include <inc/arm.h>
#include <inc/assert.h>

#include <kern/pmap.h>
#include <kern/trap.h>
#include <kern/console.h>
#include <kern/monitor.h>
#include <kern/env.h>
#include <kern/syscall.h>
#include <kern/sched.h>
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

static const char *exceptionname(int exceptno) {
    switch(exceptno) {
        case EX_UNDEFINED:
            return "Undefined instruction";
        case EX_SWI:
            return "Software interrupt";
        case EX_PREFETCH:
            return "Prefetch abort";
        case EX_DATA:
            return "Data access abort";
        case EX_IRQ:
            return "Interrupt Request (IRQ)";
        case EX_FIQ:
            return "High priority IRQ";
        default:
            panic("Unknown exception type!");
    }
}

void
print_trapframe(struct Trapframe *tf)
{
	// cprintf("TRAP frame at %p from CPU %d\n", tf, cpunum());
	cprintf("TRAP frame at %p\n", tf);
	print_regs(tf->tf_regs);
	cprintf("  trap  0x%08x %s\n", tf->tf_exceptno, exceptionname(tf->tf_exceptno));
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
	cprintf("    pc  0x%08x\n", tf->tf_pc);
	// cprintf("   lr   0x%08x\n", tf->tf_lr);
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
    for (i = 0; i<13; i++) {
        // there's prob a way to do this with printf
        if (i < 10)
	        cprintf("   r%d   0x%08x\n", i, regs[i]);
        else
	        cprintf("   r%d  0x%08x\n", i, regs[i]);
    }
}

static void
trap_dispatch(struct Trapframe *tf)
{
    switch (tf->tf_exceptno) {
	case EX_SWI: 
	    curenv->env_tf.tf_regs[0] = 
		syscall(
			tf->tf_regs[0],
			tf->tf_regs[1],
			tf->tf_regs[2], 
			tf->tf_regs[3],
			tf->tf_regs[3],
			tf->tf_regs[4]);
	    break;
	default:
	    // Unexpected trap: The user process or the kernel has a bug.
	    print_trapframe(tf);
	    panic("unexpected trap");
		env_destroy(curenv);
		return;
    }

}

    void
trap(struct Trapframe *tf)
{
	curenv->env_tf = *tf;

	trap_dispatch(tf);

	// If we made it to this point, then no other environment was
	// scheduled, so we should return to the current environment
	// if doing so makes sense.
	if (curenv && curenv->env_status == ENV_RUNNING)
	    env_run(curenv);
	else
	    sched_yield();
}

