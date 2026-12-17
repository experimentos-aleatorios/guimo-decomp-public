/* Reconstruction of t_33688:
 *   mov 0x4(%esp),%edx       ; p
 *   mov 0x8(%esp),%eax       ; arg
 *   movl $0x1aecc,0x1bc(%edx); p->field = 0x1aecc
 *   push %eax                ; arg
 *   push %edx                ; p
 *   call 0x1add0             ; g_1add0(p, arg)
 *   add $0x8,%esp
 *   ret
 */
struct g_state {
    char pad[0x1bc];
    int field;
};

extern void g_1add0(void *p, void *arg);

void t_33688(struct g_state *p, void *arg)
{
    p->field = 0x1aecc;
    g_1add0(p, arg);
}
