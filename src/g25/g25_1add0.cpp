/* Exact-match C++ decompilation of 0x1add0..0x1af8c (444 B, G25_1ADD.O).
 * Compiled with src/g25/gcc.opt + src/g25/flags_3bf0c.opt.
 */
extern "C" {
void g_16c60(void *, int, int);
void g_19540(void *, int, int);
void g_1a450(void *, int, int);
void g_6679c(void *);
void g_9940(void *);
}

struct Frame {
    unsigned char x0, x1, x2, x3;
};

struct B60 {
    unsigned char pad[0x1f4];
    struct Frame p[1];
};

struct Obj {
    unsigned char pad0[0x40];
    int x40;
    int x44;
    unsigned char pad48[0x18];
    struct B60 *b60;
    int x64;
    int frame68;
    unsigned char pad6c[0x5c];
    unsigned char c8;
    unsigned char c9;
    unsigned char padca[0xe2];
    int x1ac;
};

extern "C" void t_1add0(void *v, int flags)
{
    extern void * const vtbl_1aecc[4];
    char *b = (char *)v;

    *(const void * const **)(b + 0x1bc) = (const void * const *)vtbl_1aecc;
    if (*(int *)(b + 0xf0) == 3)
        g_16c60(b, 2, 0);
    if (*(int *)(b + 0xf0) == 4)
        g_19540(b, 2, 0);
    if (*(int *)(b + 0xf0) == 5)
        g_1a450(b, 2, 0);
    if (*(void **)(b + 0x178)) {
        g_6679c(*(void **)(b + 0x178));
        *(int *)(b + 0x178) = 0;
    }
    if (*(void **)(b + 0x17c)) {
        g_6679c(*(void **)(b + 0x17c));
        *(int *)(b + 0x17c) = 0;
    }
    if (*(void **)(b + 0x180)) {
        g_6679c(*(void **)(b + 0x180));
        *(int *)(b + 0x180) = 0;
    }
    if (*(void **)(b + 0x184)) {
        g_6679c(*(void **)(b + 0x184));
        *(int *)(b + 0x184) = 0;
    }
    if (*(void **)(b + 0x188)) {
        g_6679c(*(void **)(b + 0x188));
        *(int *)(b + 0x188) = 0;
    }
    if (flags & 1)
        g_6679c(b);
}

extern "C" void * const vtbl_1aecc[4] = { 0, 0, 0, (void *)&g_9940 };

extern "C" void l_1aee0(struct Obj *b, int *o1, int *o2, int *o3, int *o4)
{
    *o1 = (b->b60->p[b->frame68].x1 << 7) + b->x40;
    *o2 = ((b->b60->p[b->frame68].x2 + b->x1ac) << 7) + b->x44;
    *o3 = (((b->c8 - 1) - b->b60->p[b->frame68].x0) << 7) + b->x40;
    *o4 = (((b->c9 - 1) - b->b60->p[b->frame68].x3) << 7) + b->x44;
}
