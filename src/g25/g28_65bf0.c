/* EXTRA_FLAGS: -malign-jumps=4 -malign-loops=4 -malign-functions=4 -fvolatile-global */
extern char g_65780[], g_657c0[], g_65820[], g_659c0[];
extern char g_657d0[], g_65810[], g_659d0[], g_65b70[];

extern int g_85a4c, g_85a50, g_85a54, g_85a58;
extern int g_85a5c, g_85a60, g_85a64, g_85a68;
extern int g_85a6c, g_85a70, g_85a74, g_85a78;
extern int g_85a7c, g_85a80, g_85a94, g_85a98;
extern int g_85a9c, g_85aa0, g_85aa4, g_85aa8;

extern void g_67c3c(void *p, int n);
extern void g_67c94(void *p, int n);
extern int g_65648(void *p, int n);
extern void g_65728(int h);
extern void g_65b80(int mode);

int t_65bf0(int type)
{
    if ((unsigned)(type - 1) > 1u)
        return 0;

    switch (type) {
    case 1:
        g_67c3c(&g_85a4c, 4);
        g_67c3c(&g_85a50, 4);
        g_67c3c(&g_85a6c, 4);
        g_67c3c(&g_85a70, 4);
        g_67c3c(&g_85a74, 4);
        g_67c3c(&g_85a78, 4);
        g_67c3c(&g_85a7c, 4);
        g_67c3c(&g_85a80, 4);
        g_67c3c(&g_85a54, 4);
        g_67c3c(&g_85a58, 4);
        g_67c94(g_65780, (int)(g_657c0 - g_65780));
        g_67c94(g_65820, (int)(g_659c0 - g_65820));
        g_85a54 = g_65648(g_65780, 100);
        if (g_85a54 < 0)
            return 0;
        g_85a58 = g_65648(g_65820, 125);
        if (g_85a58 < 0) {
            g_65728(g_85a54);
            return 0;
        }
        g_65b80(1);
        break;
    case 2:
        g_67c3c(&g_85a5c, 4);
        g_67c3c(&g_85a60, 4);
        g_67c3c(&g_85a94, 4);
        g_67c3c(&g_85a98, 4);
        g_67c3c(&g_85a9c, 4);
        g_67c3c(&g_85aa0, 4);
        g_67c3c(&g_85aa4, 4);
        g_67c3c(&g_85aa8, 4);
        g_67c3c(&g_85a64, 4);
        g_67c3c(&g_85a68, 4);
        g_67c94(g_657d0, (int)(g_65810 - g_657d0));
        g_67c94(g_659d0, (int)(g_65b70 - g_659d0));
        g_85a64 = g_65648(g_657d0, 100);
        if (g_85a64 < 0)
            return 0;
        g_85a68 = g_65648(g_659d0, 125);
        if (g_85a68 < 0) {
            g_65728(g_85a64);
            return 0;
        }
        g_65b80(2);
        break;
    }
    return 1;
}

void l_65e40(void)
{
    g_65728(g_85a54);
    g_65728(g_85a58);
    g_65728(g_85a64);
    g_65728(g_85a68);
}
