extern void g_12a70(void *);
extern int g_11b60(void *);

struct Actor {
    unsigned char pad0[0x54];
    unsigned short f54;
    unsigned char pad56[0xa4 - 0x56];
    int fa4;
    unsigned short fa8;
    unsigned short faa;
    unsigned char padac[0xf0 - 0xac];
    int ff0;
    int ff4;
    int ff8;
    int ffc;
};

int t_168b0(struct Actor *p, int mode)
{
    switch (mode) {
    case 0:
        if (p->ff0 == 2)
            t_168b0(p, 2);
        if (p->ff0 != 0)
            return 0;
        p->ff0 = 2;
        if (p->f54 >> 1)
            p->f54 >>= 1;
        p->fa4 = 3;
        p->faa = p->f54;
        t_168b0(p, 1);
        break;

    case 2:
        p->ff0 = 0;
        p->f54 <<= 1;
        p->ffc = 0;
        p->ff8 = 0;
        break;

    case 1:
        p->ffc = 0;
        p->ff8 = 0;
        if (p->fa4 == 3)
            g_12a70(p);
        if (p->fa4 == 4 && !g_11b60(p)) {
            t_168b0(p, 2);
            break;
        }
        p->ffc = 1;
        p->ff8 = 1;
        break;
    }
    return 1;
}

__asm__(".align 4");
