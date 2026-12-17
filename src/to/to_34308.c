/* Reconstruction of 0x34308: store a constant into a field of the first
   argument, then forward both arguments to the callback at 0x1add0. */
extern void g_1add0(void *first, void *second);

void t_34308(void *ctx, void *item)
{
    *(unsigned int *)((char *)ctx + 0x1bc) = 0x1aeccU;
    g_1add0(ctx, item);
}
