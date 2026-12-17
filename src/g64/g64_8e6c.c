/* EXTRA_FLAGS: -fno-omit-frame-pointer */
extern void g_6679c(void *ptr);
extern void g_5fbc(void *p);
extern void g_4b40(void *p);

typedef struct {
    char pad0000[0x0008];
    void *f0008;
    char pad000c[0x0624 - 0x000c];
    void *f0624;
    char pad0628[0x0634 - 0x0628];
    void *f0634[10];
    char pad065c[0x3eb4 - 0x065c];
    void *f3eb4;
    char pad3eb8[0x7d74 - 0x3eb8];
    int f7d74;
    void *f7d78;
} S8e6c;

void t_8e6c(S8e6c *p)
{
    int i;

    if (p->f0008) {
        g_6679c(p->f0008);
        p->f0008 = 0;
    }

    for (i = 0; i < 10; i++) {
        if (p->f0634[i]) {
            g_6679c(p->f0634[i]);
            p->f0634[i] = 0;
        }
    }

    if (p->f0624) {
        g_6679c(p->f0624);
        p->f0624 = 0;
    }

    if (p->f3eb4) {
        g_6679c(p->f3eb4);
        p->f3eb4 = 0;
    }

    g_5fbc(p);
    g_4b40(p);

    if (p->f7d74 == 1) {
        if (p->f7d78) {
            g_6679c(p->f7d78);
            p->f7d78 = 0;
        }
    }
}

__asm__(".align 2");
