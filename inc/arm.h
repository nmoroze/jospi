#include <inc/types.h>
#include <inc/stdio.h>


static inline void
invlpg(void *addr)
{
   // TODO actually do per page
   asm volatile("mcr p15,0,r0,c8,c7,0");
}

static inline uint32_t
rttbr0(void)
{
    uint32_t val;
    asm volatile("mrc p15, 0, %0, c2, c0, 0" : "=r" (val)); // read TTBR0
    return val;
}


static inline void
lttbr0(uint32_t val)
{
    asm volatile("mcr p15, 0, %0, c2, c0, 0" : : "r" (val)); // write TTBR0
}

__attribute__((always_inline))
static inline uint32_t
rcpsr()
{
    uint32_t val;
    asm volatile("mrs %0, cpsr" : "=r" (val)); // read TTBR0
    return val;
}

__attribute__((always_inline))
static inline void
lcpsr(uint32_t val)
{
    asm volatile("msr cpsr_c, %0" : : "r" (val)); // write TTBR0
}
