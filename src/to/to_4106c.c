/* Reconstruction of t_4106c:
 *   mov 0x4(%esp),%edx      ; edx = p
 *   mov 0x8(%esp),%eax      ; eax = arg
 *   movl $0x1aecc,0x1bc(%edx)
 *   push %eax; push %edx; call 0x1add0; add $8,%esp; ret
 */

struct row_ctx {
    char before[0x1bc];
    int  status;
};

extern void g_1add0(void *ctx, void *arg);

void t_4106c(struct row_ctx *p, void *arg)
{
    p->status = 0x1aecc;
    g_1add0(p, arg);
}
