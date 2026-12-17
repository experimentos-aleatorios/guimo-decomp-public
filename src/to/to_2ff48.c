/* Reconstruction of t_2ff48:
 *   mov 0x4(%esp),%eax        ; argument
 *   mov 0xac(%eax),%eax       ; eax = arg->obj
 *   cmpl $0x2,0x20(%eax)      ; if (obj->state == 2)
 *   jne  done
 *   movl $0x0,0xd4(%eax)      ;     obj->counter = 0
 * done: ret
 */
struct row_inner {
    char before_state[0x20];
    int  state;                 /* +0x20 */
    char between[0xb0];
    int  counter;               /* +0xd4 */
};

struct row_outer {
    char before_obj[0xac];
    struct row_inner *obj;      /* +0xac */
};

void t_2ff48(struct row_outer *arg)
{
    struct row_inner *obj = arg->obj;
    if (obj->state == 2)
        obj->counter = 0;
}

__asm__(".align 4");
