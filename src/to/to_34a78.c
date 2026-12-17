/* Reconstruction of 0x34a78: set a status field, forward to helper. */
typedef struct {
    char before[0x1bc];
    int status;
} t_state;

extern void g_1add0(void *state, int value);

void t_34a78(void *state, int value)
{
    ((t_state *)state)->status = 0x1aecc;
    g_1add0(state, value);
}
