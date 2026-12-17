/* Reconstruction of 0x2bf64: store a size/flags word into the object at
   offset 0x1bc, then hand both arguments to the shared setup helper. */

extern void g_1add0(void *object, void *context);

void t_2bf64(void *object, void *context)
{
    *(unsigned int *)((char *)object + 0x1bc) = 0x1aeccU;
    g_1add0(object, context);
}
