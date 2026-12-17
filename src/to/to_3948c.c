/* Reconstruction of 0x3948c:
 *   mov 0x4(%esp),%edx        ; first argument (state pointer)
 *   mov 0x8(%esp),%eax        ; second argument
 *   movl $0x1aecc,0x1bc(%edx) ; set a status field
 *   push %eax ; push %edx ; call 0x1add0 ; add $8,%esp ; ret
 */
struct row_state {
    char reserved[0x1bc];
    unsigned int status;
};

extern void g_1add0(void *state, void *arg);

void t_3948c(struct row_state *state, void *arg)
{
    state->status = 0x1aeccU;
    g_1add0(state, arg);
}
