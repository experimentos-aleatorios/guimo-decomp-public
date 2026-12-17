/* Reconstruction of row 0x2faa8:
   mov 0x4(%esp),%eax          ; p
   mov 0xac(%eax),%eax         ; x = p->inner
   cmpl $0x2,0x20(%eax)        ; x->state == 2 ?
   jne  done
   movl $0x0,0xd4(%eax)        ; x->field_d4 = 0
   ret
*/

struct inner {
    char pad_00[0x20];
    int state;                 /* +0x20 */
    char pad_24[0xd4 - 0x24];
    int field_d4;              /* +0xd4 */
};

struct outer {
    char pad_00[0xac];
    struct inner *inner;       /* +0xac */
};

extern void t_2faa8(struct outer *p);

void t_2faa8(struct outer *p)
{
    struct inner *x = p->inner;
    if (x->state == 2)
        x->field_d4 = 0;
}

__asm__(".align 4");
