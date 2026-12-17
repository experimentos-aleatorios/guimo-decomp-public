extern "C" {
extern void g_165f0(void *, int);
}

struct B60Item {
    unsigned char x0;
    unsigned char x1;
    unsigned char x2;
    unsigned char x3;
};

struct B60 {
    char pad[0x1f4];
    B60Item p[1];
};

struct T {
    char pad0[0x20];
    int f20;
    char pad24[0x1c];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x14];
    int *f5c;
    B60 *b60;
    int f64;
    int f68;
    char pad6c[0x38];
    int fa4;
    char pada8[0x4];
    T *fac;
    char padb0[0x18];
    unsigned char fc8;
    unsigned char fc9;
    char padca[0xa];
    int fd4;
    char padd8[0xd4];
    int f1ac;
    char pad1b0[0x10];
    int f1c0;
};

struct Rect {
    unsigned int y1, x1, y0, x0;
};

static inline void edges(T *m, Rect *r)
{
    r->x0 = (m->b60->p[m->f68].x1 << 7) + m->f40;
    r->y0 = ((m->b60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    r->x1 = (((m->fc8 - 1) - m->b60->p[m->f68].x0) << 7) + m->f40;
    r->y1 = m->f44 + (((m->fc9 - 1) - m->b60->p[m->f68].x3) << 7);
}

extern "C" void t_2ee68(T *b)
{
    Rect c, a;

    switch (b->fa4) {
    case 1:
        if (b->fac->f20 == 2)
            return;
        edges(b, &c);
        edges(b->fac, &a);
        if (a.x0 < c.x0) {
            b->fa4 = 7;
            g_165f0(b, b->f5c[0]);
        }
        break;
    case 2:
        b->f1c0 = 50;
        b->fac->fd4 = 0;
        break;
    }
}

__asm__(".align 4");
