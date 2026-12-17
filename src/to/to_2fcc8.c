/* Reconstruction of the 32-byte function at 0x2fcc8.
 *
 * Semantics: the routine stores a constant in a field of the context passed
 * as first argument and then forwards both arguments to the helper at 0x1add0.
 * Nothing is returned, so the context can live in a caller-saved register
 * (%edx) all the way to the call; this yields the original compact code.
 */
struct row_ctx;
extern void g_1add0(struct row_ctx *ctx, int mode);

struct row_ctx {
    char pad[0x1bc];
    int state;
};

void t_2fcc8(struct row_ctx *ctx, int mode)
{
    ctx->state = 0x1aecc;
    g_1add0(ctx, mode);
}
