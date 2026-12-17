/* EXTRA_FLAGS: -malign-jumps=4 */
/* A predicate that forwards its argument to g_9940 and normalizes the
   result to 0/1.  The alignment of the zero-return path and of the
   section tail is part of the original object's layout. */

extern int g_9940(void *arg);

int t_36048(void *arg)
{
    if (g_9940(arg) == 0)
        return 0;
    return 1;
}

__asm__(".align 4");
