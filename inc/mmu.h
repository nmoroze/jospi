// Page directory and page table constants.
#define NPDENTRIES	4096		// page directory entries per page directory (2^(12-n), and n=0)
#define NPTENTRIES	256		// page table entries per page table

#define PGSIZE		4096
#define PTSIZE		(PGSIZE*NPTENTRIES)

#define PTXSHIFT	12		// offset of PTX in a linear address
#define PDXSHIFT	20		// offset of PDX in a linear address

#define PGTABLEFLAG	0x1		// flag indicating a pde addresses a page table
#define SMALLPGFLAG	0x2		// flag indicating a pte addresses a small page

#define PTE_W		0x10
#define PTE_U		0x20
#define PTE_P		SMALLPGFLAG
