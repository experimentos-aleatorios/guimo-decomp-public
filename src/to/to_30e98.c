/* Reconstruction of the 0x30e98 row: set a field on a state object,
 * then hand the object and the value to the shared helper. */
extern void g_1add0(void *state, int value);

struct state {
    char before[0x1bc];
    int code;
};

void t_30e98(struct state *p, int value)
{
    p->code = 0x1aecc;
    g_1add0(p, value);
}
