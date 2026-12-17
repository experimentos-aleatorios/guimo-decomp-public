/*
 * Reconstruction of row 0x30338.
 *
 *   mov 0x4(%esp),%eax          eax = p
 *   mov 0xac(%eax),%eax         eax = p->inner
 *   cmpl $0x2,0x20(%eax)        if (p->inner->flag != 2) skip
 *   jne  ...
 *   movl $0x0,0xd4(%eax)        p->inner->value = 0
 *   ret
 */

struct g_inner {
    unsigned char pad0[0x20];   /* offset 0x00 */
    int           flag;         /* offset 0x20 */
    unsigned char pad1[0xd4 - 0x24];
    int           value;        /* offset 0xd4 */
};

struct g_outer {
    unsigned char pad[0xac];
    struct g_inner *inner;      /* offset 0xac */
};

void t_30338(struct g_outer *p)
{
    struct g_inner *q = p->inner;
    if (q->flag == 2)
        q->value = 0;
}

__asm__(".align 4");
