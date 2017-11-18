// Simple command-line kernel monitor useful for
// controlling the kernel and exploring the system interactively.

#include <inc/stdio.h>
#include <inc/string.h>
#include <inc/memlayout.h>
#include <inc/assert.h>
#include <inc/x86.h>

#include <kern/console.h>
#include <kern/monitor.h>
#include <kern/kdebug.h>
#include <kern/trap.h>
#include <kern/env.h>

#include <kern/pmap.h> 

#define CMDBUF_SIZE	80	// enough for one VGA text line


struct Command {
	const char *name;
	const char *desc;
	// return -1 to force monitor to exit
	int (*func)(int argc, char** argv, struct Trapframe* tf);
};

static struct Command commands[] = {
	{ "help", "Display this list of commands", mon_help },
	{ "kerninfo", "Display information about the kernel", mon_kerninfo },
	{ "backtrace", "Display stack backtrace", mon_backtrace },
	{ "sm", "Display physical page mappings", mon_showmappings },
	{ "changeperm", "Set permissions for physical page", mon_changeperm },
	{ "dumpmem", "Dump memory", mon_dumpmem },
	{ "continue", "Continue execution of interrupted user program", mon_continue },
	{ "step", "Single step through execution of interrupted user program", mon_step },
};

/***** Implementations of basic kernel monitor commands *****/

int
mon_help(int argc, char **argv, struct Trapframe *tf)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(commands); i++)
		cprintf("%s - %s\n", commands[i].name, commands[i].desc);
	return 0;
}

int
mon_kerninfo(int argc, char **argv, struct Trapframe *tf)
{
	extern char _start[], entry[], etext[], edata[], end[];

	cprintf("Special kernel symbols:\n");
	cprintf("  _start                  %08x (phys)\n", _start);
	cprintf("  entry  %08x (virt)  %08x (phys)\n", entry, entry - KERNBASE);
	cprintf("  etext  %08x (virt)  %08x (phys)\n", etext, etext - KERNBASE);
	cprintf("  edata  %08x (virt)  %08x (phys)\n", edata, edata - KERNBASE);
	cprintf("  end    %08x (virt)  %08x (phys)\n", end, end - KERNBASE);
	cprintf("Kernel executable memory footprint: %dKB\n",
		ROUNDUP(end - entry, 1024) / 1024);
	return 0;
}

int
mon_backtrace(int argc, char **argv, struct Trapframe *tf)
{
	cprintf("Stack backtrace:\n");
	uint32_t *ebp_ptr = (uint32_t *) read_ebp();
	for(;;) {
		struct Eipdebuginfo info;
		uint32_t eip = *(ebp_ptr + 1);

		int status = debuginfo_eip(eip, &info);
		
		uint32_t args[5];
		int i;
		for(i=0; i<5; i++) 
			args[i] = *(ebp_ptr + i + 2);
		
		cprintf("  ebp %08x  eip %08x  args %08x %08x %08x %08x %08x\n", 
			ebp_ptr, eip, args[0], args[1], args[2], args[3], args[4]);
		cprintf("         %s:%d: %.*s+%d\n", 
			info.eip_file, info.eip_line, 
			info.eip_fn_namelen, info.eip_fn_name,
			eip - info.eip_fn_addr);

		if((*ebp_ptr) == 0)
			break;

		ebp_ptr = (uint32_t *)(*ebp_ptr);
	}

	return 0;
}

int
mon_showmappings(int argc, char **argv, struct Trapframe *tf) {
	if (argc < 3) {
		cprintf("Usage: sm start_addr end_addr \n"); 
		return 1; 
	}
	uint32_t start_addr = strtol(argv[1], 0, 16); 
	uint32_t end_addr = strtol(argv[2], 0, 16); 
	size_t i; 
	for(i = ROUNDDOWN(start_addr, PGSIZE); i <= ROUNDDOWN(end_addr, PGSIZE); i += PGSIZE) {
		pte_t *page_table_entry = pgdir_walk(kern_pgdir, (void *) i, 0); 
		if(page_table_entry == NULL) {
			cprintf("0x%x is not mapped to a physical page!\n", i); 
			continue; 
		}
		cprintf("\n"); 
		cprintf("virtual address: 0x%08x \n", i); 
		cprintf("physical address: 0x%08x \n", PTE_ADDR(*page_table_entry)); 
		cprintf("permissions bits: \n");
		cprintf("  PTE_U: %d\n", (*page_table_entry & PTE_U) > 0); 
		cprintf("  PTE_W: %d\n", (*page_table_entry & PTE_W) > 0); 
	}
	return 0; 
}

int
mon_changeperm(int argc, char **argv, struct Trapframe *tf) {
	if (argc < 4) {
		cprintf("Usage: changeperm addr bit[u/w] setting[0/1] \n"); 
		return 1; 
	}
	uint32_t addr = strtol(argv[1], 0, 16); 
	addr = ROUNDDOWN(addr, PGSIZE); 
	pte_t *page_table_entry = pgdir_walk(kern_pgdir, (void *) addr, 0); 
	if(page_table_entry == NULL) {
		cprintf("0x%08x is not mapped to a physical page!\n", addr); 
		return 1;
	}

	int user_perm = 0; 
  if (strcmp(argv[2], "u") == 0) 
		user_perm = 1;
	else if (strcmp(argv[2], "w") == 0)
		user_perm = 0; 
	else {
		cprintf("Usage: changeperm addr bit[u/w] setting[0/1] \n"); 
		return 1; 
	}

	cprintf("%d\n", user_perm); 

	int setting = strtol(argv[3], 0, 10); 
	if (setting < 0 || setting > 1) {
		cprintf("Usage: changeperm  addr bit[u/w] setting[0/1] \n"); 
		return 1; 
	}
	
	cprintf("virtual address: 0x%08x \n", addr); 
	cprintf("physical address: 0x%08x \n", PTE_ADDR(*page_table_entry)); 
	cprintf("old permissions bits: \n");
	cprintf("  PTE_U: %d\n", (*page_table_entry & PTE_U) > 0); 
	cprintf("  PTE_W: %d\n", (*page_table_entry & PTE_W) > 0); 

	if (user_perm) {
		if (setting) 
			*page_table_entry |= PTE_U; 
		else
			*page_table_entry &= ~PTE_U;
	}
	else {
		if (setting)
			*page_table_entry |= PTE_W;
		else
			*page_table_entry &= ~PTE_W;
	}

	cprintf("new permission bits: \n"); 
	cprintf("  PTE_U: %d\n", (*page_table_entry & PTE_U) > 0); 
	cprintf("  PTE_W: %d\n", (*page_table_entry & PTE_W) > 0); 
	
	return 0; 
}

int
mon_dumpmem(int argc, char **argv, struct Trapframe *tf) {
	if (argc < 4) {
		cprintf("Usage: dumpmem type[v/p] start_addr end_addr \n");
		return 1;
	}

	int is_physaddr = 0; 
	if (strcmp(argv[1], "p") == 0)
		is_physaddr = 1;
	else if (strcmp(argv[1], "v") == 0)
		is_physaddr = 0;
	else {
		cprintf("Usage: dumpmem type[v/p] start_addr end_addr \n");
		return 1;
	}
	

	uint32_t start_addr = strtol(argv[2], 0, 16); 
	uint32_t end_addr = strtol(argv[3], 0, 16); 

	if (is_physaddr) {
		start_addr = (uint32_t) KADDR(start_addr);
		end_addr = (uint32_t) KADDR(end_addr); 
	}

	uintptr_t i;
	for (i = start_addr; i < end_addr; i+=32) {
		int *ptr = (void *) i; 
		cprintf("%08x %08x %08x %08x %08x %08x %08x %08x \n", 
			*(ptr), *(ptr+1), *(ptr+2), *(ptr+3), 
			*(ptr+4), *(ptr+5), *(ptr+6), *(ptr+7)); 
	}
	return 0; 
}

int 
mon_continue(int argc, char **argv, struct Trapframe *tf) {
	if (curenv->env_status != ENV_RUNNING) {
		cprintf("No process running!\n"); 
		return 1; 
	}
	curenv->env_tf.tf_eflags &= ~(1 << 8); 
	env_run(curenv); 
	return 0; 
}

int
mon_step(int argc, char **argv, struct Trapframe *tf) {
	if (curenv->env_status != ENV_RUNNING) {
		cprintf("No process running!\n"); 
		return 1; 
	}
	curenv->env_tf.tf_eflags |= 1 << 8; 
	env_run(curenv); 
	return 0; 
}

/***** Kernel monitor command interpreter *****/

#define WHITESPACE "\t\r\n "
#define MAXARGS 16

static int
runcmd(char *buf, struct Trapframe *tf)
{
	int argc;
	char *argv[MAXARGS];
	int i;

	// Parse the command buffer into whitespace-separated arguments
	argc = 0;
	argv[argc] = 0;
	while (1) {
		// gobble whitespace
		while (*buf && strchr(WHITESPACE, *buf))
			*buf++ = 0;
		if (*buf == 0)
			break;

		// save and scan past next arg
		if (argc == MAXARGS-1) {
			cprintf("Too many arguments (max %d)\n", MAXARGS);
			return 0;
		}
		argv[argc++] = buf;
		while (*buf && !strchr(WHITESPACE, *buf))
			buf++;
	}
	argv[argc] = 0;

	// Lookup and invoke the command
	if (argc == 0)
		return 0;
	for (i = 0; i < ARRAY_SIZE(commands); i++) {
		if (strcmp(argv[0], commands[i].name) == 0)
			return commands[i].func(argc, argv, tf);
	}
	cprintf("Unknown command '%s'\n", argv[0]);
	return 0;
}

void
monitor(struct Trapframe *tf)
{
	char *buf;

	cprintf("Welcome to the JOS kernel monitor!\n");
	cprintf("Type 'help' for a list of commands.\n");

	if (tf != NULL)
		print_trapframe(tf);

	while (1) {
		buf = readline("K> ");
		if (buf != NULL)
			if (runcmd(buf, tf) < 0)
				break;
	}
}
