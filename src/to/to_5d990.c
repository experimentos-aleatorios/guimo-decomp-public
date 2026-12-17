/* reconstruction of row 0x5d990 */
extern int g_859c8;
extern void g_64694(void *);

struct row_ctx {
    int a;
    int b;
    int state;
    char pad[0xc];
    void *payload;
};

void t_5d990(struct row_ctx *ctx)
{
    if (ctx->state == 1 && g_859c8 == 0)
        g_64694(ctx->payload);
}
