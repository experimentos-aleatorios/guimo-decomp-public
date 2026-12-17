struct g_s2f278 {
    char pad[0x1bc];
    int field;
};

extern void g_1add0(void *p, void *a);

void t_2f278(struct g_s2f278 *p, void *a)
{
    p->field = 0x1aecc;
    g_1add0(p, a);
}
