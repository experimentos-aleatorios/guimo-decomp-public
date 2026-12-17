extern "C" {
    void g_16c60(void *, int, int);
    int g_1d114(void *);
    void g_1d5c4(void *, int);
    void g_1ce74(void);
    void g_29960(void);
    void g_29ad0(void);
    void g_2a3c0(void);
    void g_2af50(void);
}

struct B {
    char pad0[0x2b4];
    int f2b4;
};

extern "C" int t_2b1a0(B *self)
{
    if (self->f2b4 == 1) {
        g_16c60(self, 0, 0);
        self->f2b4 = 0;
    }
    if (g_1d114(self) == 1)
        return 1;
    return 0;
}

extern "C" void l_2b1f0(void *a, int b)
{
    *(void **)((char *)a + 0x1bc) = (void *)0x2b248;
    g_1d5c4(a, b);
}

struct vt_ent {
    short d, i;
    void *p;
};

extern "C" const vt_ent vt_1D[7] = {
    {0, 0, 0},
    {0, 0, (void *)t_2b1a0},
    {0, 0, (void *)g_1ce74},
    {0, 0, (void *)g_29960},
    {0, 0, (void *)g_29ad0},
    {0, 0, (void *)g_2a3c0},
    {0, 0, (void *)g_2af50},
};

extern "C" const vt_ent vt_1B[7] = {
    {0, 0, 0},
    {0, 0, (void *)g_1d114},
    {0, 0, (void *)g_1ce74},
    {0, 0, (void *)g_29960},
    {0, 0, (void *)g_29ad0},
    {0, 0, (void *)g_2a3c0},
    {0, 0, (void *)g_2af50},
};
