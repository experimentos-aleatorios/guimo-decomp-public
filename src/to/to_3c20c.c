/* Reconstruction of t_3c20c:
 *   mov 0x4(%esp),%edx      ; p
 *   mov 0x8(%esp),%eax      ; q
 *   movl $0x1aecc,0x1bc(%edx)
 *   push %eax ; push %edx ; call g_1add0 ; add $8,%esp ; ret
 */

struct row_ctx {
    char reserved[0x1bc];
    int mode;
};

extern void g_1add0(void *ctx, void *arg);

void t_3c20c(struct row_ctx *p, void *q)
{
    p->mode = 0x1aecc;
    g_1add0(p, q);
}

__asm__(".align 4");
