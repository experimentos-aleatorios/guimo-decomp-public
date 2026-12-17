extern "C" {
extern int g_8512c;
extern int g_7512c[];

extern int g_9940(void *);
extern void g_11b60(void *);
extern void g_12a70(void *);
extern int g_a790(void *);
extern void g_a750(void *);
extern int g_150c0(void *);
extern void g_9900(void *, int, void *);
extern int g_15f30(void *, int, int);
extern void g_165f0(void *, int);
extern void g_9e60(void *);
}

struct Frame {
    unsigned char x0, x1, x2, x3;
};

struct B60 {
    char pad[0x1f4];
    struct Frame p[1];
};

struct T {
    char pad0[0x20];    /* 0x00 */
    int f20;            /* 0x20 */
    int f24;            /* 0x24 */
    char pad28[0x8];    /* 0x28 */
    int f30;            /* 0x30 */
    short f34;          /* 0x34 */
    short f36;          /* 0x36 */
    short f38;          /* 0x38 */
    short f3a;          /* 0x3a */
    short f3c;          /* 0x3c */
    unsigned char f3e;  /* 0x3e */
    char pad3f[0x1];    /* 0x3f */
    int f40;            /* 0x40 */
    int f44;            /* 0x44 */
    int f48;            /* 0x48 */
    char pad4c[0xc];    /* 0x4c */
    int f58;            /* 0x58 */
    void *f5c;          /* 0x5c */
    struct B60 *f60;    /* 0x60 */
    int f64;            /* 0x64 */
    int f68;            /* 0x68 */
    int f6c;            /* 0x6c */
    char pad70[0x8];    /* 0x70 */
    int f78;            /* 0x78 */
    char pad7c[0x20];   /* 0x7c */
    int f9c;            /* 0x9c */
    int fa0;            /* 0xa0 */
    int fa4;            /* 0xa4 */
    char padA8[0x4];    /* 0xa8 */
    struct T *fac;      /* 0xac */
    char padB0[0x18];   /* 0xb0 */
    unsigned char fc8;  /* 0xc8 */
    unsigned char fc9;  /* 0xc9 */
    char padCA[0x92];   /* 0xca */
    int f15c;           /* 0x15c */
    char pad160[0x4c];  /* 0x160 */
    int f1ac;           /* 0x1ac */
    char pad1b0[0x14];  /* 0x1b0 */
    int f1c4;           /* 0x1c4 */
    int f1c8;           /* 0x1c8 */
    char pad1cc[0xdc];  /* 0x1cc */
    int f2a8;           /* 0x2a8 */
    int f2ac;           /* 0x2ac */
};

static inline void edges(struct T *m, unsigned int *x0, unsigned int *y0, unsigned int *x1, unsigned int *y1)
{
    *x0 = (m->f60->p[m->f68].x1 << 7) + m->f40;
    *y0 = ((m->f60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    *x1 = (((m->fc8 - 1) - m->f60->p[m->f68].x0) << 7) + m->f40;
    *y1 = (((m->fc9 - 1) - m->f60->p[m->f68].x3) << 7) + m->f44;
}

#define RAND_12C() (g_8512c <= 0x3fff ? g_7512c[g_8512c++] % 0x12c \
                                     : (g_8512c = 0, g_7512c[0] % 0x12c))

extern "C" void t_249a8(struct T *self)
{
    self->f24 = 0x3d;
    self->f20 = 3;
    self->f15c = 0x12;
    self->f1c4 = 5;
    self->f1c8 = 3;
    self->f30 = -1;
    self->f34 = 0x4b;
    self->f36 = 0x6400;
    self->f38 = 3;
    self->f3a = 0xc0;
    self->f3c = 0x270;
    self->f3e = 0x10;
    self->f6c = 0;
    self->f78 = 1;
    self->f9c = 3;
    self->fa0 = 1;
    self->fa4 = 2;
    self->f2a8 = RAND_12C();
    self->f2ac = 1;
}

extern "C" int l_24a98(struct T *self)
{
    struct T *o;
    int r;
    unsigned int x1, y1, x2, y2;
    unsigned int ox1, oy1, ox2, oy2;

    if (!g_9940(self))
        return 0;
    if (self->fa4 == 6)
        return 1;
    if (self->fa4 == 4)
        g_11b60(self);
    if (self->fa4 == 3)
        g_12a70(self);
    if (!g_a790(self))
        g_a750(self);
    if ((unsigned int)(self->fa4 - 3) > 1u) {
        if (--self->f2a8 <= 0) {
            g_12a70(self);
            self->f2a8 = RAND_12C();
            self->f2ac = 1;
        }
    }
    if (self->f2ac != 1)
        goto tail;
    if (g_150c0(self) != 1)
        goto tail;
    o = self->fac;
    if (o->f24 == 0x3d)
        return 1;
    if (o->f20 == 2)
        return 1;
    if (o->f20 == 1 && o->f48 < 0)
        return 1;
    if (self->f9c == 0) {
        edges(self, &x1, &y1, &x2, &y2);
        edges(self->fac, &ox1, &oy1, &ox2, &oy2);
        if (((y1 + y2) >> 1) <= oy1) {
            g_9900(self, 3, self->fac);
            r = 0;
        } else {
            g_9900(self, 1, self->fac);
            r = 3;
        }
    } else {
        edges(self, &x1, &y1, &x2, &y2);
        edges(self->fac, &ox1, &oy1, &ox2, &oy2);
        if (((y1 + y2) >> 1) <= oy1) {
            g_9900(self, 2, self->fac);
            r = 0;
        } else {
            g_9900(self, 0, self->fac);
            r = 3;
        }
    }
    if (g_15f30(self->fac, 0x14, r) == 1)
        self->f58 += 0x14;
    g_165f0(self, *(int *)self->f5c);
    self->f2ac = 0;
tail:
    g_9e60(self);
    return 1;
}
