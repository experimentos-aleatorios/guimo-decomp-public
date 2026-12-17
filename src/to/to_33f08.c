/* Reconstruction of row 0x33f08.
 *
 * The row sets a status/identity word in a context structure and then
 * forwards the context and a caller-supplied value to a helper.
 */
struct g_1aecc {
    char pad[0x1bc];
    int state;
};

extern void g_1add0(struct g_1aecc *ctx, int value);

void t_33f08(struct g_1aecc *ctx, int value)
{
    ctx->state = 0x1aecc;
    g_1add0(ctx, value);
}

__asm__(".align 4");
