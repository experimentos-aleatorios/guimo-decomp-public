struct row_ctx {
    char pad[0x1bc];
    int state;
};

extern void g_1add0(void *ctx, void *arg);

void t_2d374(struct row_ctx *ctx, void *arg)
{
    ctx->state = 0x1aecc;
    g_1add0(ctx, arg);
}
