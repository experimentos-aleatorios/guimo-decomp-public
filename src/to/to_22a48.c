/* Reconstruction of t_22a48.
 *   mov  0x4(%esp),%edx        ; first argument (p)
 *   mov  0x8(%esp),%eax        ; second argument (a)
 *   movl $0x29090,0x1bc(%edx)  ; p->field = 0x29090
 *   push %eax ; push %edx      ; call g_1d5c4(p, a)
 */
extern void g_1d5c4(void *p, void *a);

void t_22a48(void *p, void *a)
{
    *(int *)((char *)p + 0x1bc) = 0x29090;
    g_1d5c4(p, a);
}
