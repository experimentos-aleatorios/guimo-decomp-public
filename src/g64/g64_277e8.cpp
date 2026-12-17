extern "C" {
extern int g_98c0(void *, int);
}

struct ObjB0 {
    char pad[0x24];
    int f24;
};

struct T {
    char pad0[0x14];
    void *f14;
    char pad18[0x8];
    int f20;
    char pad24[0x1c];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x54];
    int f9c;
    char pada0[0x4];
    int fa4;
    char pada8[0x8];
    ObjB0 *fb0;
    char padb4[0xe0];
    unsigned int f194;
    unsigned int f198;
    char pad19c[0x24];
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
    char pad208[0x14];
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
    int f2a0;
    char pad2a4[0x4];
    int f2a8;
};

extern "C" void t_277e8(T *b)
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

    if (b->f204 == 1) {
        if (b->fb0->f24 == 0x53 || g_98c0(b, 10) == 1) {
            b->f2a0 = 300;
        } else if (b->f21c == 0 && (b->fa4 == 1 || b->fa4 == 2)) {
            b->f2a8 = 1;
            b->f194 = b->f40;
            b->f198 = b->f44;
            b->fa4 = 4;
            b->f298 = 1;
            b->f23c = 1;
        }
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
