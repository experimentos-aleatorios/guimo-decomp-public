/* EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer -malign-jumps=2 -malign-functions=4 */

struct g_b {
    char a[0x20];
    int f20;
    int f24;
    char b[0xa4 - 0x28];
    int a4;
    char c[0x174 - 0xa8];
    int f174;
};

struct g_a {
    char a[0x10];
    void *f10;
    void *f14;
    char b[0x5c - 0x18];
    void **f5c;
    char c[0xa4 - 0x60];
    int a4;
    char d[0xac - 0xa8];
    struct g_b *ac;
    char e[0xd4 - 0xb0];
    int d4;
};

extern "C" void g_165f0(void *, void *);
extern "C" void g_5daf0(void *, int);
extern "C" void g_4be20(void *, const char *);

extern "C" void t_34bb8(struct g_a *p)
{
    if (p->a4 == 1 && p->ac->f20 == 0) {
        p->a4 = 4;
        g_165f0(p, *p->f5c);
        g_5daf0(p->f10, 4);
        p->ac->f174 = 200;
        g_4be20(p->f14, "Let's fish!");
    }
    if (p->ac->f24 == 61) {
        p->ac->a4 = 6;
        p->d4 = 0;
    }
}
