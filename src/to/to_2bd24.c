/* EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer -malign-jumps=4 */
extern int g_9940(void *);

int t_2bd24(void *p)
{
    if (g_9940(p) == 0)
        return 0;
    return 1;
}
__asm__(".align 4");
