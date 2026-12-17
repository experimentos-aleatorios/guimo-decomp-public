struct cb_state {
    char reserved[0x1bc];
    int mode;
};

extern void g_1add0(void *state, void *value);

void t_2c9d4(void *state, void *value)
{
    ((struct cb_state *)state)->mode = 0x1aecc;
    g_1add0(state, value);
}
