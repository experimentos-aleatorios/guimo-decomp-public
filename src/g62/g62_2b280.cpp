extern "C" {
    void g_9740(void *, int, int, int, int, int);
    void g_1d3f4(void *);
    void g_2b110(void *);
}

struct A0 {
    char pad0[0x1bc];
    void *vptr;
    A0(int a1, int a2, int a3, int a4, int a5) {
        g_9740(this, a1, a2, a3, a4, a5);
        vptr = (void *)0x1d5e4;
    }
};

struct A1 : public A0 {
    A1(int a1, int a2, int a3, int a4, int a5) : A0(a1, a2, a3, a4, a5) {
        g_1d3f4(this);
    }
};

struct B : public A1 {
    char pad1[0x2a4 - 0x1c0];
    int f2a4;
    int f2a8;
    int f2ac;
    int f2b0;
    void init_b() {
        vptr = (void *)0x2b248;
        f2ac = 1;
        f2b0 = 0;
        f2a8 = 0;
        f2a4 = 0x3c;
    }
    B(int a1, int a2, int a3, int a4, int a5);
};

struct D : public A1 {
    char pad1[0x2a4 - 0x1c0];
    int f2a4;
    int f2a8;
    int f2ac;
    int f2b0;
    D(int a1, int a2, int a3, int a4, int a5);
};

D::D(int a1, int a2, int a3, int a4, int a5) : A1(a1, a2, a3, a4, a5)
{
    vptr = (void *)0x2b248;
    f2ac = 1;
    f2b0 = 0;
    f2a8 = 0;
    f2a4 = 0x3c;
    vptr = (void *)0x2b210;
    g_2b110(this);
}

B::B(int a1, int a2, int a3, int a4, int a5) : A1(a1, a2, a3, a4, a5)
{
    init_b();
}
