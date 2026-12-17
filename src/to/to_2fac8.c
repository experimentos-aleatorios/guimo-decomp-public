/* reconstructed row 0x2fac8:
 *   mov 0x4(%esp),%edx ; mov 0x8(%esp),%eax
 *   movl $0x1aecc,0x1bc(%edx)
 *   push %eax ; push %edx ; call 0x1add0 ; add $8,%esp ; ret
 */

extern void g_1add0(void *p, void *arg);

struct g_state {
    char before[0x1bc];
    int  marker;
};

void t_2fac8(struct g_state *p, void *arg)
{
    p->marker = 0x1aecc;
    g_1add0(p, arg);
}
