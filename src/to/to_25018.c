/* EXTRA_FLAGS:  */
/* Reconstruction of row 0x25018:
 *   mov 0x4(%esp),%edx        -> p
 *   mov 0x8(%esp),%eax        -> a
 *   movl $0x29090,0x1bc(%edx) -> p->field = 0x29090
 *   push %eax; push %edx      -> callee-pop args (a, p)
 *   call 0x1d5c4              -> g_1d5c4(p, a)
 *   add $0x8,%esp; ret        -> caller-cleanup, cdecl
 *   lea 0x0(%esi),%esi        -> 3-byte padding in .text
 */
struct row_25018 {
    char pad[0x1bc];
    unsigned int field;
};

extern void g_1d5c4(void *, void *);

void t_25018(struct row_25018 *p, void *a)
{
    p->field = 0x29090u;
    g_1d5c4(p, a);
}
