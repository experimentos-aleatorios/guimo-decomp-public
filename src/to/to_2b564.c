/* Reconstruction of row 0x2b564.
 * Two cdecl arguments; store the 16-bit-derived constant into the field at
 * offset 0x1bc of the first argument, then tail-call the helper with both.
 */
extern void g_1add0(void *first, void *second);

void t_2b564(void *p, void *second)
{
    *(unsigned int *)((char *)p + 0x1bc) = 0x1aeccU;
    g_1add0(p, second);
}
