/* Reconstruction of the 32-byte row at 0x2e8b8.
 *
 *   mov 0x4(%esp),%edx          ; p
 *   mov 0x8(%esp),%eax          ; v
 *   movl $0x1aecc,0x1bc(%edx)   ; p->field = 110028
 *   push %eax / push %edx       ; cdecl args (p, v)
 *   call 0x1add0
 *   add $8,%esp / ret
 */
extern void g_1add0(void *p, void *v);

void t_2e8b8(void *p, void *v)
{
    *(unsigned int *)((char *)p + 0x1bc) = 0x1aeccU;
    g_1add0(p, v);
}
