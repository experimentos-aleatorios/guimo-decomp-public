/* Reconstruction of 0x5de40:
 *   mov 0x4(%esp),%eax
 *   cmpl $0x1,0x8(%eax)
 *   jne  skip
 *   call 0x5f910
 * skip: ret
 */
extern void g_5f910(void);

void t_5de40(int *p)
{
    if (p[2] == 1)
        g_5f910();
}
