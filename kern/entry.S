#include <inc/memlayout.h>

// To keep this in the first portion of the binary.
.section ".text.entry"
 
// Make _start global.
.globl _start
 
// Entry point for the kernel.
// r15 -> should begin execution at 0x8000.
// r0 -> 0x00000000
// r1 -> 0x00000C42
// r2 -> 0x00000100 - start of ATAGS
// preserve these registers as argument for kernel_main

#define	RELOC(x) ((x) - KERNBASE)

_start:
	// Setup the regular and IRQ stack.

    // abort mode
    mov r4,#0xD7
    msr cpsr_c,r4
    ldr sp, =abortstacktop

    // irq mode
    mov r4,#0xD2
    msr cpsr_c,r4
    ldr sp, =irqstacktop

    // (PSR_SVC_MODE|PSR_FIQ_DIS|PSR_IRQ_DIS)
    mov r4,#0xD3
    msr cpsr_c,r4
    ldr sp, =bootstacktop
 
	// Clear out bss.
	ldr r4, =__bss_start
	ldr r9, =__bss_end
	mov r5, #0
	mov r6, #0
	mov r7, #0
	mov r8, #0
	b       2f
 
1:
	// store multiple at r4.
	stmia r4!, {r5-r8}
 
	// If we are still below bss_end, loop.
2:
	cmp r4, r9
	blo 1b

	// set up MMU

	// set up domain access stuff
    mov r6, #0x3
	mcr p15, 0, r6, c3, c0, 0

	// TTBCR setup
	mrc p15, 0, r5, c2, c0, 2
	and r5, r5, #0x7ffffff8 // clear first bit and last 3 bits
	// Leave n as 0, so that we don't need to use TTBR1.
	// technically recommended ARM way: /// orr r5, r5, #0x2 // set n to 2, so x is 12, which allows addressing page table with granularity of 2^12 bytes (size of page in JOS)
	mcr p15, 0, r5, c2, c0, 2 // write r5 as TTBCR
	// TTBR0 setup
	mrc p15, 0, r5, c2, c0, 0 // read TTBR0 as r5
	and r5, r5, #0x3fc0 // clear first 18 bits and last 6 bits (we need to clear first 18-n bit, and n=0)
	// for n=2 case: // and r5, r5, #0xfc0 // clear first 20 bits and last 6 bits


	ldr r6, =entry_pgdir
	sub r6, r6, #KERNBASE
	orr r5, r5, r6
	mov r6, #0

	mcr p15, 0, r5, c2, c0, 0 // write r5 as TTBR0

	// turn MMU on
	mrc p15, 0, r5, c1, c0, 0
	orr r5, r5, #0x1
	mcr p15, 0, r5, c1, c0, 0

	mov r5, #0 // reset r5 to 0

	// Call kernel entry point
	ldr r3, =arm_init
	blx r3
 
	// halt
halt:
	wfe
	b halt

.globl GET32
GET32:
    ldr r0,[r0]
    bx lr

.globl PUT32
PUT32:
    str r1,[r0]
    bx lr



.data
	.p2align 12
	.globl exceptionstack
exceptionstack:
	.space 16384 // KSTKSIZE / 2
	.global abortstacktop 
abortstacktop:
	.space 16384 // KSTKSIZE / 2
	.global irqstacktop 
irqstacktop:

	.p2align	12 // PGSHIFT
	.globl	bootstack
bootstack:
	.space	32768 // KSTKSIZE
	.globl bootstacktop
bootstacktop:
