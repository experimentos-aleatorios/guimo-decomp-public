/* Reconstruction of row 0x3c71c: store a constant into a struct field,
 * then forward both arguments to the helper at 0x1add0. */
extern void g_1add0(void *first, void *second);

void t_3c71c(void *obj, void *arg)
{
    *(int *)((char *)obj + 0x1bc) = 0x1aecc;
    g_1add0(obj, arg);
}
