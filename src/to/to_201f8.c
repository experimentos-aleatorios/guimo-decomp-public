/* EXTRA_FLAGS: -malign-jumps=5 */
/* Row 0x201f8: call the external predicate on the argument; return true
 * exactly when its result is 1.  The jump target is aligned to 32 bytes to
 * match the original block layout, and the trailing alignment pad closes the
 * 48-B layout slice. */
extern int g_1d114(int arg);

int t_201f8(int arg)
{
    if (g_1d114(arg) == 1)
        return 1;
    return 0;
}

__asm__(".align 4");
