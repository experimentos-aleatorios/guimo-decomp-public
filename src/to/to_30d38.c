/* Reconstruction of the 0x30d38 row:
 *   mov 0x4(%esp),%edx ; mov 0x8(%esp),%eax
 *   movl $0x1aecc,0x1bc(%edx)
 *   push %eax ; push %edx ; call 0x1add0 ; add $8,%esp ; ret
 */
struct g_State {
    char pad[0x1bc];
    unsigned int kind;
};

extern void g_1add0(struct g_State *state, void *arg);

void t_30d38(struct g_State *state, void *arg)
{
    state->kind = 0x1aecc;
    g_1add0(state, arg);
}
