/* Reconstruction of row 0x5d950: frameless callback wrapper. */

struct g_ctx {
    void *first;          /* +0x00, passed to callback */
    int   spare;          /* +0x04 */
    int   mode;           /* +0x08, must equal 1 */
};

extern int g_64814(void *arg, void *first);

int t_5d950(struct g_ctx *ctx, void *arg)
{
    int r;

    if (ctx->mode != 1) return 1;
    r = g_64814(arg, ctx->first);
    *((int *)((char *)ctx + 0x18)) = r;
    if (r == 0) return 0;
    return 1;
}

__asm__(".align 4");
