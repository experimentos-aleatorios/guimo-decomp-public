/* EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4 */
/* Row 0x65508 (144-B slice 0x65508..0x65598, object G64_0ED5.O, carrier src/g64/g64.c).
 * Genuine readable C (cc1, --tu g64 + EXTRA_FLAGS:
 * -malign-jumps=4 -malign-loops=2 -malign-functions=4).
 *
 * Millisecond busy-wait delay: converts `ms` to timer ticks via `g_859d0`
 * (ticks per ms), reads the current tick count from the custom PIT ISR
 * counter (`g_859e4`) when active (`g_859dc == 1`) or BIOS clock ticks
 * (`g_6a730(0, 0)`) otherwise, and spins until `ticks` have elapsed.
 */

extern float g_859d0;
extern unsigned char g_859dc;
extern unsigned long g_859e4;
extern unsigned long g_6a730(int, unsigned long);

static inline unsigned long get_ticks(void)
{
    if (g_859dc == 1)
        return g_859e4;
    return g_6a730(0, 0);
}

void t_65508(unsigned long ms)
{
    unsigned long ticks = (unsigned long)(ms * g_859d0);
    unsigned long start = get_ticks();

    while (get_ticks() - start < ticks)
        ;
}

__asm__(".align 4");
