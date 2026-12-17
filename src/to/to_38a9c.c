struct g_38a9c_ctx {
    char reserved[0x1bc];
    int state;
};

extern void g_1add0(void *ctx, void *value);

void t_38a9c(void *ctx, void *value)
{
    struct g_38a9c_ctx *p = (struct g_38a9c_ctx *)ctx;

    p->state = 0x1aecc;
    g_1add0(ctx, value);
}
