extern void g_67c3c(void *lockaddr, unsigned long locksize);
extern void g_67c94(void *lockaddr, unsigned long locksize);
extern void g_9254(void);
extern void g_92d4(void *p);
extern void g_91e4(void *p);
extern int g_674ac(const char *s1, const char *s2);

extern unsigned char g_85134[256];
extern unsigned char g_85234;
extern int g_732a8;
extern char **g_732a4;
extern char g_9134[];

typedef struct {
    int f00;
} S9144;

S9144 *t_9144(S9144 *p)
{
    int i;

    g_67c3c(g_85134, 0x100);
    g_67c3c(&g_85234, 1);
    g_67c94((void *)g_9254, (unsigned long)g_92d4 - (unsigned long)g_9254);
    g_92d4(p);
    g_85234 = 0;
    g_91e4(p);
    p->f00 = 1;

    for (i = 1; i < g_732a8; i++) {
        if (g_674ac(g_732a4[i], g_9134) == 0) {
            p->f00 = 0;
            break;
        }
    }

    return p;
}

__asm__(".align 4");
