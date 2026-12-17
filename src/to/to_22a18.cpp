/* EXTRA_FLAGS: -m486 -malign-jumps=4 */
extern "C" {

extern int g_1d114(void *p);

int t_22a18(void *p)
{
    if (g_1d114(p) == 1)
        return 1;
    return 0;
}

} /* extern "C" */

__asm__(".align 4");
