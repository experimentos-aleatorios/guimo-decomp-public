/* Reconstruction of the 0x22e88 row (32-byte slice).
 *
 * The carrier has two cdecl arguments: a state block pointer and a value.
 * It stores the (absolute) vptr value 0x29090 in the block's f_1bc field,
 * then calls the base-destructor helper with (state, value), which pushes
 * the value first and the state pointer second.  The field is a pointer,
 * so the store is a pointer assignment and the state pointer stays live
 * in %edx as the store's base across the call setup.
 *
 * This is the same source shape as the family of wrappers in
 * src/tier/tier_o.c (t_22a48, t_22c98, t_23048, ...):
 *     p->f1bc = (void *)g_29090;
 *     fn_1d5c4(p, v);
 */

struct row_state {
    char pad[0x1bc];
    void *f_1bc;
};

extern void g_1d5c4(void *state, void *value);

void t_22e88(struct row_state *p, void *value)
{
    p->f_1bc = (void *)0x29090;
    g_1d5c4(p, value);
}
