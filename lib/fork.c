// implement fork from user space

#include <inc/string.h>
#include <inc/lib.h>

// PTE_COW marks copy-on-write page table entries.
// It is one of the bits explicitly allocated to user processes (PTE_AVAIL).
#define PTE_COW		0x800

void
print_regs(struct PushRegs *regs)
{
	cprintf("  edi  0x%08x\n", regs->reg_edi);
	cprintf("  esi  0x%08x\n", regs->reg_esi);
	cprintf("  ebp  0x%08x\n", regs->reg_ebp);
	cprintf("  oesp 0x%08x\n", regs->reg_oesp);
	cprintf("  ebx  0x%08x\n", regs->reg_ebx);
	cprintf("  edx  0x%08x\n", regs->reg_edx);
	cprintf("  ecx  0x%08x\n", regs->reg_ecx);
	cprintf("  eax  0x%08x\n", regs->reg_eax);
}

void
print_utrapframe(struct UTrapframe *tf)
{
	cprintf("TRAP frame at %p from env %d\n", tf, thisenv->env_id);
	print_regs(&tf->utf_regs);
	// If this trap was a page fault that just happened
	// (so %cr2 is meaningful), print the faulting linear address.
	cprintf("  fva  0x%08x\n", tf->utf_fault_va);
	cprintf("  err  0x%08x", tf->utf_err);
	// For page faults, print decoded fault error code:
	// U/K=fault occurred in user/kernel mode
	// W/R=a write/read caused the fault
	// PR=a protection violation caused the fault (NP=page not present).
	cprintf(" [%s, %s, %s]\n",
		tf->utf_err & 4 ? "user" : "kernel",
		tf->utf_err & 2 ? "write" : "read",
		tf->utf_err & 1 ? "protection" : "not-present");
	cprintf("  eip  0x%08x\n", tf->utf_eip);
	cprintf("  flag 0x%08x\n", tf->utf_eflags);
	cprintf("  esp  0x%08x\n", tf->utf_esp);
}

//
// Custom page fault handler - if faulting page is copy-on-write,
// map in our own private writable copy.
//
static void
pgfault(struct UTrapframe *utf)
{
	void *addr = (void *) utf->utf_fault_va;
	uint32_t err = utf->utf_err;
	int r;

	// Check that the faulting access was (1) a write, and (2) to a
	// copy-on-write page.  If not, panic.
	// Hint:
	//   Use the read-only page table mappings at uvpt
	//   (see <inc/memlayout.h>).

	// LAB 4: Your code here.
	unsigned pn = ((uint32_t) addr) / PGSIZE;
	if (!(err & FEC_WR && uvpt[pn] & PTE_COW)) {
		print_utrapframe(utf);
		panic("pgfault: unhandled user level page fault");
	}

	// Allocate a new page, map it at a temporary location (PFTEMP),
	// copy the data from the old page to the new page, then move the new
	// page to the old page's address.
	// Hint:
	//   You should make three system calls.
	if ((r = sys_page_alloc(0, PFTEMP, PTE_U | PTE_P | PTE_W)) < 0)
		panic("pgfault: %e from sys_page_alloc", r);

	memmove(PFTEMP, ROUNDDOWN(addr, PGSIZE), PGSIZE);

	r = sys_page_map(0, PFTEMP, 0, 
			(void *) (pn<<12), PTE_U | PTE_P | PTE_W);
	if (r < 0)
		panic("pgfault: %e in sys_page_map", r);

	if((r = sys_page_unmap(0, PFTEMP)) < 0)
		panic("pgfault: %e in sys_page_unmap", r);

}

//
// Map our virtual page pn (address pn*PGSIZE) into the target envid
// at the same virtual address.  If the page is writable or copy-on-write,
// the new mapping must be created copy-on-write, and then our mapping must be
// marked copy-on-write as well.  (Exercise: Why do we need to mark ours
// copy-on-write again if it was already copy-on-write at the beginning of
// this function?)
//
// Returns: 0 on success, < 0 on error.
// It is also OK to panic on error.
//
static int
duppage(envid_t envid, unsigned pn)
{
	int r;
	pte_t pte = uvpt[pn];
	void * va = (void *) (pn * PGSIZE);

	if (pte & PTE_SHARE) {
		r = sys_page_map(0, va, envid, va, pte & PTE_SYSCALL);
		if (r < 0)
			return r;
	}
	else if (pte & PTE_W || pte & PTE_COW) {
		r = sys_page_map(0, va, 
			envid, va, PTE_P | PTE_U | PTE_COW); 
		if (r < 0)
			return r;
		r = sys_page_map(0, va, 0, 
				va, PTE_P | PTE_U | PTE_COW); 
	}
	else if (pte & PTE_P) {
		r = sys_page_map(0, va, envid, va, PTE_P | PTE_U); 
		if (r < 0)
			// error during page map
			return r;
	}

	return 0;
}

//
// User-level fork with copy-on-write.
// Set up our page fault handler appropriately.
// Create a child.
// Copy our address space and page fault handler setup to the child.
// Then mark the child as runnable and return.
//
// Returns: child's envid to the parent, 0 to the child, < 0 on error.
// It is also OK to panic on error.
//
// Hint:
//   Use uvpd, uvpt, and duppage.
//   Remember to fix "thisenv" in the child process.
//   Neither user exception stack should ever be marked copy-on-write,
//   so you must allocate a new page for the child's user exception stack.
//
envid_t
fork(void)
{
	// LAB 4: Your code here.
	set_pgfault_handler(&pgfault); 
	envid_t id;
	if ((id = sys_exofork()) < 0) {
		return id;
	}

	int r;
	if (id > 0) { 
		// parent
		int c;
		unsigned pn; 
		for (c = 0; c < PDX(UTOP); c++) {
			if (uvpd[c] & PTE_P) {
				for (pn = c * 1024; pn < (c+1) * 1024; pn++) {
					if (pn == PGNUM(UXSTACKTOP-PGSIZE)) continue;
					if((r = duppage(id, pn)) < 0)
						panic("fork: %e", r);
				}
			}	
		}

		r = sys_page_alloc(id, (void *) (UXSTACKTOP - PGSIZE), 
				PTE_U | PTE_P | PTE_W);
		if (r < 0)
			return r;
		
		r = sys_env_set_pgfault_upcall(id, thisenv->env_pgfault_upcall);
		if (r < 0)
			return r;

		if ((r = sys_env_set_status(id, ENV_RUNNABLE)) < 0)
			panic("fork: %e", r);
	}
	else {
		// child
		thisenv = &envs[ENVX(sys_getenvid())];
	}

	return id; 
}

// Challenge!
int
sfork(void)
{
	panic("sfork not implemented");
	return -E_INVAL;
}
