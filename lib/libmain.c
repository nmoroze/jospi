// Called from entry.S to get us going.
// entry.S already took care of defining envs, pages, uvpd, and uvpt.

#include <inc/lib.h>
#include <inc/memlayout.h>

extern void umain(int argc, char **argv);

const volatile struct Env *thisenv;
const char *binaryname = "<unknown>";

//const volatile struct Env envs[NENV];

void
libmain(int argc, char **argv)
{
	// set thisenv to point at our Env structure in envs[].
	// LAB 3: Your code here.
	cprintf("envs %x\n", &envs[0]);
	uint32_t id = sys_getenvid();
	cprintf("envs %x\n", &envs[0]);
	uint32_t x = (uint32_t) &envs[ENVX(id)];
	cprintf("envs %x\n", &envs[0]);
	thisenv = (struct Env*) x;
	cprintf("envs %x\n", &envs[0]);

	// save the name of the program so that panic() can use it
	if (argc > 0)
		binaryname = argv[0];

	// call user main routine
	umain(argc, argv);

	// exit gracefully
	exit();
}
