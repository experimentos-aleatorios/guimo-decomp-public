/* Reconstruction of row 0x26788: a setter followed by a two-argument call. */
extern void g_1d5c4(void *obj, void *value);

void t_26788(void *obj, void *value)
{
    *(unsigned int *)((char *)obj + 0x1bc) = 0x29090u;
    g_1d5c4(obj, value);
}
