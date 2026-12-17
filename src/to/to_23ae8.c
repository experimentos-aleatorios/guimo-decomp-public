/* Reconstruction of the 0x23ae8 row: set a field on the object, then
   forward both arguments to the shared callback. */
extern void g_1d5c4(void *obj, void *arg);

void t_23ae8(void *obj, void *arg)
{
    *(unsigned int *)((char *)obj + 0x1bc) = 0x29090u;
    g_1d5c4(obj, arg);
}
