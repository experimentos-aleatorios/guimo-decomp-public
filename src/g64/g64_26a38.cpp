extern "C" {
extern int g_98c0(void *, int);
extern void g_15240(void *);
}

struct T {
    char pad0[0x14];
    void *f14;
    char pad18[0x2];
    unsigned char f1a;
    char pad1b[0x5];
    int f20;
    char pad24[0x28];
    short f4c;
    char pad4e[0x4e];
    int f9c;
    char pada0[0x4];
    int fa4;
    char pada8[0xb4];
    int f15c;
    char pad160[0x54];
    int f1b4;
    char pad1b8[0x8];
    int f1c0;
    int f1c4;
    char pad1c8[0x4];
    int f1cc;
    int f1d0;
    int f1d4;
    char pad1d8[0x14];
    T *f1ec;
    char pad1f0[0x10];
    int f200;
    int f204;
    char pad208[0xc];
    int f214;
    char pad218[0x4];
    int f21c;
    char pad220[0x4];
    int f224;
    int f228;
    char pad22c[0x8];
    int f234;
    int f238;
    int f23c;
    char pad240[0x10];
    int f250;
    char pad254[0x3c];
    int f290;
    char pad294[0x4];
    int f298;
    int f29c;
};

extern "C" void t_26a38(T *b)
{
    int v1 = g_98c0(b, 1);
    int v0 = g_98c0(b, 0);
    int v3 = g_98c0(b, 3);
    int v2 = g_98c0(b, 2);

    if ((b->f200 == 1 && (b->f1ec->f20 != b->f1c4 || b->f1ec->f20 != 0)) || b->f200 == 0) {
        if (((v1 == 1 || v3 == 1) && b->f9c == 0) || ((v0 == 1 || v2 == 1) && b->f9c == 3)) {
            b->f1cc += 40;
            if (++b->f290 > 3)
                b->f250 = 1;
        }
        if (v0 == 1 || v2 == 1) {
            b->f224 = 2;
            if (b->f1c0 == 0)
                b->f234 = *(int *)((char *)b->f14 + 0x1f5c4);
            b->f238 = 0;
            b->f228 = b->f224;
        }
        if (v1 == 1 || v3 == 1) {
            b->f224 = 3;
            if (b->f1c0 == 0)
                b->f234 = *(int *)((char *)b->f14 + 0x1f5c4);
            b->f238 = 0;
            b->f228 = b->f224;
        }
        if ((v3 == 1 && b->f9c == 0) || (v2 == 1 && b->f9c == 3))
            b->f1d0 += 4;
    }

    if (b->f204 == 1
        && ((b->f214 == 1 && b->f1a != 10) || b->f214 == 0)
        && b->f21c == 0
        && (b->fa4 == 1 || b->fa4 == 2)) {
        b->f298 = 1;
        if (b->f1b4 <= 0) {
            int saved = b->f15c;
            b->f15c = 0x4d;
            b->f4c = 0;
            g_15240(b);
            b->f15c = saved;
        }
        b->f23c = 1;
    }

    if (b->f23c == 1 && (b->fa4 == 1 || b->fa4 == 2))
        b->f23c = 0;

    if (b->f298 == 1) {
        if (--b->f29c <= 0) {
            b->f1d4 += 4;
            b->f298 = 0;
            b->f29c = 10;
        }
    }
}

__asm__(".align 4");
