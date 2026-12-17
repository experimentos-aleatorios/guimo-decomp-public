extern void g_1add0(void *p, void *q);

struct g_state {
    char before[0x1bc];
    int count;
};

void t_2ff68(struct g_state *s, void *arg)
{
    s->count = 0x1aecc;
    g_1add0(s, arg);
}
