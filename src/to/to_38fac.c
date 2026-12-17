/* Reconstruction for row 0x38fac.
 * cdecl: arg at 0x4(%esp) -> %edx, arg at 0x8(%esp) -> %eax.
 * Stores 0x1aecc into the word at offset 0x1bc of the first argument,
 * then tail-calls nothing: it calls g_1add0(first, second) and returns.
 */
struct g_s {
    char  pad[0x1bc];
    unsigned int field;   /* offset 0x1bc */
};

extern void g_1add0(void *first, void *second);

void t_38fac(void *first, void *second)
{
    ((struct g_s *)first)->field = 0x1aecc;
    g_1add0(first, second);
}
