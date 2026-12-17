struct g_state {
    char before[0x1bc];
    int event;
};

extern void g_1add0(void *state, void *context);

void t_3fd2c(void *state, void *context)
{
    ((struct g_state *)state)->event = 0x1aecc;
    g_1add0(state, context);
}
