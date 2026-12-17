extern "C" {
extern int g_8512c;
extern int g_7512c[];
extern char g_1d5e4[];
extern char g_28e18[];

extern void g_9740(void *, void *, void *, void *, void *, void *);
extern void g_1d3f4(void *);
extern void g_247f8(void *);
extern void g_24118(void *, void *);
extern void g_49840(void *, void *, unsigned short, unsigned short, int);
}

struct Arr {
    signed char v[50][18];
};

struct Flags {
    signed char v[10];
};

struct Mid {
    int f0;
    void *f04;
    void *f08;
    void *f0c;
    void *f10;
    void *f14;
    char pad18[0x1c];
    unsigned short f34;
    char pad36[0xa];
    unsigned int f40;
    unsigned int f44;
    int f48;
    short f4c;
    char pad4e[0x4e];
    int f9c;
    char pada0[0x11c];
    void *vptr;

    inline void init_mid() {
        g_1d3f4(this);
    }

    inline Mid(void *a1, void *a2, void *a3, void *a4, void *a5) {
        g_9740(this, a1, a2, a3, a4, a5);
        vptr = g_1d5e4;
        init_mid();
    }
};

struct T : Mid {
    char pad1c0[0x150];
    Arr b310;
    Arr b694;
    Flags fa18;
    int fa24;

    inline T(void *a1, void *a2, void *a3, void *a4, void *a5)
        : Mid(a1, a2, a3, a4, a5) {
        vptr = g_28e18;
        g_247f8(this);
    }
};

static inline bool rand_zero(int n)
{
    if (g_8512c <= 0x3fff)
        return (g_7512c[g_8512c++] % n) == 0;
    g_8512c = 0;
    return (g_7512c[0] % n) == 0;
}

static inline void init_f4c(T *c)
{
    int n = c->f34;
    c->f4c = (g_8512c <= 0x3fff) ? (g_7512c[g_8512c++] % n)
                                 : (g_8512c = 0, g_7512c[0] % n);
}

extern "C" void t_24358(T *self)
{
    T *child = new T(self->f14, self->f04, self->f08, self->f0c, self->f10);
    child->fa18 = self->fa18;
    child->b310 = self->b310;
    if (rand_zero(3))
        g_24118(child, &child->b310);
    child->b694 = child->b310;
    g_49840(self->f14, child,
            (unsigned short)(self->f40 >> 7),
            (unsigned short)(self->f44 >> 7),
            self->f9c);
    init_f4c(child);
}

__asm__(".align 4");
