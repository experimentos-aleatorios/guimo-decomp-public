/* EXTRA_FLAGS: -malign-jumps=2 */
/* Row 0x654a8 -- timer calibration helper (src/g64/g64.c).
 *
 * The high-resolution tick counter g_859e4 is widened to 64 bits, then
 * reduced by the quotient of the caller's 32-bit adjustment value and the
 * tick-to-millisecond scale g_859d4.  The difference is truncated toward zero
 * as a 64-bit integer and its low word is saved in g_859e8.
 */
extern unsigned int g_859e4;
extern float g_859d4;
extern int g_859e8;

void t_654a8(int adjust)
{
    long long ticks = (unsigned int)g_859e4;
    long long result = (long long)((double)ticks - (double)adjust / (double)g_859d4);
    g_859e8 = (int)result;
}

__asm__(".align 4");
