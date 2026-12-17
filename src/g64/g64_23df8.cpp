struct S {
    char pad0[0xa4];
    int fa4;
    char pad1[0x1cc - 0xa8];
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int f1dc;
    char pad2[0x218 - 0x1e0];
    int f218;
    int f21c;
    int f220;
    char pad3[0x260 - 0x224];
    int f260;
    char pad4[0x2a4 - 0x264];
    int f2a4;
    char pad5[0x2b0 - 0x2a8];
    int f2b0;
    int f2b4;
    int f2b8;
    int f2bc;
    int f2c0;
    char pad6[0x694 - 0x2c4];
    signed char b694[50][18];
    signed char fa18[256];
};

extern "C" void t_23df8(struct S *p)
{
    int i, j;

    for (i = 0; i <= 0x31; i++) {
        int ok = 1;
        for (j = 0; j <= 0xa; j++) {
            if (((signed char *)p + i * 0x12)[0x694 + j] != -1) {
                switch (j) {
                case 0:
                    if (p->fa18[((signed char *)p + i * 0x12)[0x694 + j]] != 1)
                        ok = 0;
                    break;
                case 1:
                    if ((signed char)p->f218 != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                case 2:
                    if ((signed char)p->f220 != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                case 3:
                    if ((signed char)p->f21c != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                case 4:
                    if ((signed char)p->f2b0 != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                case 5:
                    if ((signed char)p->f260 != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                case 6:
                    if ((signed char)p->f2a4 != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                case 7:
                    if ((signed char)p->fa4 != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                case 8:
                    if ((signed char)p->f2c0 != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                case 9:
                    if ((signed char)p->f2b4 != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                case 10:
                    if ((signed char)p->f2b8 != ((signed char *)p + i * 0x12)[0x694 + j])
                        ok = 0;
                    break;
                }
            }
        }
        if (ok == 1) {
            int k;
            for (k = 0; k <= 6; k++) {
                switch (k) {
                case 0:
                    if (((signed char *)p + i * 0x12)[0x69f + k] == 1)
                        p->f1cc++;
                    else if (((signed char *)p + i * 0x12)[0x69f + k] == 0)
                        p->f1cc--;
                    break;
                case 1:
                    if (((signed char *)p + i * 0x12)[0x69f + k] == 1)
                        p->f1d0++;
                    else if (((signed char *)p + i * 0x12)[0x69f + k] == 0)
                        p->f1d0--;
                    break;
                case 2:
                    if (((signed char *)p + i * 0x12)[0x69f + k] == 1)
                        p->f1d4++;
                    else if (((signed char *)p + i * 0x12)[0x69f + k] == 0)
                        p->f1d4--;
                    break;
                case 3:
                    if (((signed char *)p + i * 0x12)[0x69f + k] == 1)
                        p->f1d8++;
                    else if (((signed char *)p + i * 0x12)[0x69f + k] == 0)
                        p->f1d8--;
                    break;
                case 4:
                    if (((signed char *)p + i * 0x12)[0x69f + k] == 1)
                        p->f1dc++;
                    else if (((signed char *)p + i * 0x12)[0x69f + k] == 0)
                        p->f1dc--;
                    break;
                case 5:
                    if (((signed char *)p + i * 0x12)[0x6a0 + k] == 1)
                        p->fa18[((signed char *)p + i * 0x12)[0x69f + k]] = 1;
                    else if (((signed char *)p + i * 0x12)[0x6a0 + k] == 0)
                        p->fa18[((signed char *)p + i * 0x12)[0x69f + k]] = 0;
                    break;
                case 6:
                    break;
                }
            }
        }
    }
}

__asm__(".align 4\n");
