/* Reconstruction of row 0x33d98:
 *   mov 0x4(%esp),%edx       ; ctx
 *   mov 0x8(%esp),%eax       ; arg
 *   movl $0x1aecc,0x1bc(%edx)
 *   push %eax
 *   push %edx
 *   call g_1add0
 *   add $0x8,%esp
 *   ret
 */
struct g_ctx {
    char reserved[0x1bc];
    int status;
};

extern void g_1add0(void *ctx, void *arg);

void t_33d98(struct g_ctx *ctx, void *arg)
{
    ctx->status = 0x1aecc;
    g_1add0(ctx, arg);
}
