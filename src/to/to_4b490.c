/* Reconstruction of the 64-byte row at 0x4b490. */

extern void g_67bfc(void *dst, void *src);
extern void g_2e30(void *a, void *b, void *c, int d, int e, void *f);

struct g_state {
    void *field0;
    void *field4;
    char rest[0x1f794 - 8];
    void *field1f794;
};

void t_4b490(void *arg)
{
    struct g_state *state = (struct g_state *)arg;
    char buffer[48];

    g_67bfc(buffer, (void *)0x4b3b0);
    g_2e30(state->field1f794, buffer, state->field4, 0, 0, (void *)0x23c80);
}

__asm__(".align 4");
