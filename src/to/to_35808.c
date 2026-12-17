/* Reconstruction of row 0x35808: store a constant into a struct field,
 * then forward both arguments to a helper. */
extern void g_1add0(void *, void *);

void t_35808(void *p, void *arg)
{
    *(int *)((char *)p + 0x1bc) = 0x1aecc;
    g_1add0(p, arg);
}
