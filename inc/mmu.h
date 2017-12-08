// Page directory and page table constants.

#define PGNUM(la)	(((uintptr_t) (la)) >> PTXSHIFT)
#define PDX(la)		((((uintptr_t) (la)) >> PDXSHIFT) & 0xfff)
#define PTX(la)		((((uintptr_t) (la)) >> PTXSHIFT) & 0xff)

#define PGADDR(d, t, o)	((void*) ((d) << PDXSHIFT | (t) << PTXSHIFT | (o)))


#define NPDENTRIES	4096		// page directory entries per page directory (2^(12-n), and n=0)
#define NPTENTRIES	256		// page table entries per page table

#define PGSIZE		4096
#define PGSHIFT		12		// log2(PGSIZE)

#define PTSIZE		(PGSIZE*NPTENTRIES)

#define PTXSHIFT	12		// offset of PTX in a linear address
#define PDXSHIFT	20		// offset of PDX in a linear address

#define PGTABLEFLAG	0x1		// flag indicating a pde addresses a page table
#define SMALLPGFLAG	0x2		// flag indicating a pte addresses a small page

#define PDE_P       PGTABLEFLAG

#define PTE_W		0x10
#define PTE_U		0x20
#define PTE_P		SMALLPGFLAG
#define PTE_DEV		0x8		// flag indicating device memory

#define PTE_ADDR(pte)	((physaddr_t) (pte) & ~0xFFF)


// CPSR Flags
//
