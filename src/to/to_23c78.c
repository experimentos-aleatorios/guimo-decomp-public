/* Readable reconstruction of row 0x23c78.
 *
 * The selector is the second stack argument (the first is the caller's
 * hidden context pointer).  Only the two sentinel values 0 and 5 select the
 * success path; every other selector fails.
 */
int t_23c78(void *context, int kind)
{
    if (kind == 0 || kind == 5)
        return 1;
    return 0;
}

/* Section-alignment tail of the original object (no instructions). */
__asm__(".align 4");
