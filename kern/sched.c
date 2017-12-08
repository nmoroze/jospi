#include <inc/assert.h>
#include <inc/arm.h>
#include <kern/env.h>
#include <kern/pmap.h>
#include <kern/monitor.h>

void sched_halt(void);

// Choose a user environment to run and run it.
void
sched_yield(void)
{
	struct Env *idle;

	// Implement simple round-robin scheduling.
	//
	// Search through 'envs' for an ENV_RUNNABLE environment in
	// circular fashion starting just after the env this CPU was
	// last running.  Switch to the first such environment found.
	//
	// If no envs are runnable, but the environment previously
	// running on this CPU is still ENV_RUNNING, it's okay to
	// choose that environment.
	//
	// Never choose an environment that's currently running on
	// another CPU (env_status == ENV_RUNNING). If there are
	// no runnable environments, simply drop through to the code
	// below to halt the cpu.

	// LAB 4: Your code here.
	cprintf("sched is here mom\n");
	int curenv_index;
	if (curenv == NULL) // if we haven't called any envs before
		curenv_index = -1; 
	else
		curenv_index = ENVX(curenv->env_id); 

	cprintf("sched is here mom 2\n");
	int i; 
	for (i = 1; i <= NENV; i++) {
	    cprintf("iter %d\n", i);
		int env_index = (curenv_index + i) % NENV; 
		if (envs[env_index].env_status == ENV_RUNNABLE 
				|| envs[env_index].env_status == ENV_DYING) 
			env_run(&envs[env_index]); 
	}

	cprintf("sched is here mom 3\n");
	if (curenv != NULL && curenv->env_status == ENV_RUNNING) 
		env_run(curenv); 

	cprintf("sched is here mom 4\n");
	// sched_halt never returns
	sched_halt();
}

// Halt this CPU when there is nothing to do. Wait until the
// timer interrupt wakes it up. This function never returns.
//
void
sched_halt(void)
{
	int i;

	// For debugging and testing purposes, if there are no runnable
	// environments in the system, then drop into the kernel monitor.
	for (i = 0; i < NENV; i++) {
		if ((envs[i].env_status == ENV_RUNNABLE ||
		     envs[i].env_status == ENV_RUNNING ||
		     envs[i].env_status == ENV_DYING))
			break;
	}
	if (i == NENV) {
		cprintf("No runnable environments in the system!\n");
		while (1)
			monitor(NULL);
	}

	// Mark that no environment is running on this CPU
	curenv = NULL;
	    uint32_t ttbr0 = rttbr0();
	    ttbr0 &= 0x3fff; // clear first 18 bits
	    ttbr0 |= (PADDR(kern_pgdir) & ~0x3fff);
	    lttbr0(ttbr0);


	// Reset stack pointer, enable interrupts and then halt.
// TODO?????????
////////////////////////	asm volatile (
////////////////////////		"movl $0, %%ebp\n"
////////////////////////		"movl %0, %%esp\n"
////////////////////////		"pushl $0\n"
////////////////////////		"pushl $0\n"
////////////////////////		// Uncomment the following line after completing exercise 13
////////////////////////		"sti\n"
////////////////////////		"1:\n"
////////////////////////		"hlt\n"
////////////////////////		"jmp 1b\n"
////////////////////////	: : "a" (thiscpu->cpu_ts.ts_esp0));
}

