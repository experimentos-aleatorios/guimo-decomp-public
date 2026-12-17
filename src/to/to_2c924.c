/* EXTRA_FLAGS:  */
extern void g_1add0(void *first, void *second);

void t_2c924(void *state, void *value)
{
    *(unsigned int *)((char *)state + 0x1bc) = 0x1aeccU;
    g_1add0(state, value);
}
