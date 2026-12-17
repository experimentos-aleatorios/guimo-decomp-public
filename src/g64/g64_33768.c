extern int g_9940(void *);
extern void g_16c20(void *);
extern void g_11b60(void *);
extern void g_169f0(void *, void *);
extern void g_9e60(void *);
extern void g_33828(void *);

struct Obj {
    unsigned char pad0[0x9c];
    int f9c;                /* 0x9c */
    int fa0;                /* 0xa0 */
    int fa4;                /* 0xa4 */
    unsigned char padA8[0x1c0 - 0xa8];
    int f1c0;               /* 0x1c0 */
};

int t_33768(struct Obj *s)
{
    if (s->f1c0 == 100) {
        if (s->f9c == 0) {
            s->f1c0 = 1;
            s->f9c = 3;
        } else {
            s->f1c0 = 0;
        }
    }

    if (!g_9940(s)) {
        g_16c20(s);
        return 0;
    }

    if (s->fa4 == 6)
        return 1;

    if (s->fa4 == 4)
        g_11b60(s);

    g_169f0(s, (void *)g_33828);
    g_9e60(s);
    return 1;
}
__asm__(".align 4");
