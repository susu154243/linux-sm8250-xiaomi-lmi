#ifndef _LINUX_LMI_PROBE_H
#define _LINUX_LMI_PROBE_H
#include <asm/memory.h>
#include <asm/barrier.h>

static inline void lmi_paint(u32 c)
{
	u64 a, end = 0x9c000000UL + 0x02300000UL;
	volatile u32 *q = (volatile u32 *)__va(0x9c000000UL);
	for (; (u64)q < (u64)__va(end); q++)
		*q = c;
	dsb(sy);
	for (a = 0x9c000000UL; a < end; a += 64)
		asm volatile("dc cvac, %0" :: "r"((void *)__va(a)) : "memory");
	dsb(ish);
}

static inline void lmi_spin(unsigned secs)
{
	u64 f, t0, t1;
	asm volatile("mrs %0, cntfrq_el0" : "=r"(f));
	asm volatile("isb" ::: "memory");
	asm volatile("mrs %0, cntvct_el0" : "=r"(t0));
	do {
		asm volatile("mrs %0, cntvct_el0" : "=r"(t1));
		cpu_relax();
	} while (t1 - t0 < f * secs);
}

static inline void lmi_beacon(u32 c, unsigned secs)
{
	lmi_spin(secs);
	lmi_paint(c);
}
#endif
