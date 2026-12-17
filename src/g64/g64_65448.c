/* EXTRA_FLAGS: -malign-jumps=4 */
/* Row 0x65448 (96-B slice, object G64_0781.O, carrier src/g64/g64.c).
 *
 * Timer-rate helper: if the current tick counter (g_859e4) is below the
 * saved start counter (g_859e8), return 0.  Otherwise take the unsigned
 * tick delta, convert it to floating point via 64-bit integer load, scale
 * by g_859d4, and truncate to a 64-bit signed integer, returning the low
 * 32-bit word.
 */
extern unsigned int g_859e4;
extern unsigned int g_859e8;
extern float g_859d4;

int t_65448(void)
{
    unsigned int start = g_859e8;
    unsigned int now = g_859e4;
    long long ticks;

    if (now < start) {
        return 0;
    }
    ticks = (long long)(unsigned long long)(now - start);
    return (int)(long long)(ticks * g_859d4);
}

__asm__(".align 4");
