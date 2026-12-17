/* Reconstruction of 0x39a5c:
 *   mov 0x4(%esp),%edx        ; first argument (state pointer)
 *   mov 0x8(%esp),%eax        ; second argument (value)
 *   movl $0x1aecc,0x1bc(%edx) ; state->field = 0x1aecc
 *   push %eax ; push %edx     ; call g_1add0(state, value)
 *   add $8,%esp ; ret
 */
extern void g_1add0(void *state, void *value);

struct row_state {
    char reserved[0x1bc];
    int mode;                 /* offset 0x1bc */
};

void t_39a5c(void *state, void *value)
{
    ((struct row_state *)state)->mode = 0x1aecc;
    g_1add0(state, value);
}
