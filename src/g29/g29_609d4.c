/* row 0x609d4 reconstruction */

struct sample {
    char *data;                 /* 0x00 */
    char name[22];              /* 0x04..0x19 */
    unsigned short len;         /* 0x1a */
    signed char finetune;       /* 0x1c */
    unsigned char volume;       /* 0x1d */
    unsigned short loop_start;  /* 0x1e */
    unsigned short loop_len;    /* 0x20 */
};

struct S {
    char pad0[0x14];
    struct sample *samples;     /* 0x14 */
    unsigned char b18;          /* 0x18 */
    unsigned char b19;          /* 0x19 */
    unsigned char order[0x80];  /* 0x1a..0x99 */
    char pad9a[0xa0 - 0x9a];
    unsigned char *a0;          /* 0xa0 */
    int a4;                     /* 0xa4 */
    int a8;                     /* 0xa8 */
};

struct E {
    int f00;                    /* 0x00 */
    char *f04;                  /* 0x04 */
    unsigned int f08;           /* 0x08 */
    int f0c;                    /* 0x0c */
    unsigned int f10;           /* 0x10 */
    unsigned int f14;           /* 0x14 */
    int f18;                    /* 0x18 */
    int f1c;                    /* 0x1c */
    unsigned int f20;           /* 0x20 */
    int f24;                    /* 0x24 */
    int f28;                    /* 0x28 */
    int f2c;                    /* 0x2c */
    int f30;                    /* 0x30 */
    int f34;                    /* 0x34 */
    int f38;                    /* 0x38 */
    int f3c;                    /* 0x3c */
    int f40;                    /* 0x40 */
    int f44;                    /* 0x44 */
    int f48;                    /* 0x48 */
    int f4c;                    /* 0x4c */
    int f50;                    /* 0x50 */
    int f54;                    /* 0x54 */
    int f58;                    /* 0x58 */
    int f5c;                    /* 0x5c */
    int f60;                    /* 0x60 */
    int f64;                    /* 0x64 */
};

extern struct S *g_86fb8;
extern int g_86fc0;
extern int g_86fc4;
extern int g_86fc8;
extern int g_86fb0;
extern int g_86f9c;
extern unsigned char *g_86fb4;
extern int g_86fa0;
extern unsigned int g_86f98;
extern int g_86fa4;
extern int g_86fa8;
extern int g_86fcc;
extern int g_86fd0;
extern int g_86fd4;
extern int g_859c8;
extern unsigned int g_85468[];
extern struct E g_86c54[];

void t_609d4(void)
{
    int i;
    int key;
    int ctl;
    int n;
    unsigned int v;
    int x;

    if (g_86fc0) {
        g_86fc0 = 0;
        g_86fb0 = g_86fc8;
        g_86f9c = g_86fb8->order[g_86fb0];
        g_86fb4 = g_86fb8->a0 + ((g_86f9c * g_86fb8->a8) << 8);
        if (g_86fc4)
            g_86fb4 += g_86fc4 * g_86fb8->a8 * 4;
        g_86fa0 = g_86fc4;
    }

    for (i = 0; i < g_86fb8->a8; i++) {
        key = g_86fb4[0];
        ctl = g_86fb4[1] >> 4;
        n = ((g_86fb4[1] & 0xf) << 8) | g_86fb4[2];
        g_86c54[i].f30 = g_86fb4[3];
        g_86c54[i].f2c = 0;

        if (key != 0 && ctl != 3 && ctl != 5) {
            g_86c54[i].f28 = -1;
            key--;
            g_86c54[i].f00 = key;
            g_86c54[i].f04 = g_86fb8->samples[key].data;
            g_86c54[i].f08 = 0;
            g_86c54[i].f14 = g_86fb8->samples[key].len;
            g_86c54[i].f18 = g_86fb8->samples[key].volume;
        }

        if (n != 0xfff && ctl != 3 && ctl != 5) {
            g_86c54[i].f28 = -1;
            g_86c54[i].f24 = n;
            g_86c54[i].f20 = g_85468[g_86fb8->samples[g_86c54[i].f00].finetune + n];
            g_86c54[i].f10 = g_86f98 / g_86c54[i].f20;
            g_86c54[i].f44 = 0;
            g_86c54[i].f48 = 0;
            g_86c54[i].f58 = 0;
            g_86c54[i].f5c = 0;
        }

        switch (ctl) {
        case 0:
            if (g_86c54[i].f28 == -1 && g_86c54[i].f30 != 0) {
                g_86c54[i].f28 = 0;
                g_86c54[i].f2c = 1;
            }
            break;
        case 1:
            g_86c54[i].f28 = 1;
            break;
        case 2:
            g_86c54[i].f28 = 2;
            break;
        case 3:
            g_86c54[i].f28 = 3;
            if (g_86c54[i].f30 != 0)
                g_86c54[i].f34 = g_86c54[i].f30;
            if (n != 0xfff)
                g_86c54[i].f38 = g_85468[g_86fb8->samples[g_86c54[i].f00].finetune + n];
            break;
        case 4:
            g_86c54[i].f28 = 6;
            if (g_86c54[i].f30 != 0) {
                g_86c54[i].f4c = g_86c54[i].f30 >> 4;
                g_86c54[i].f40 = g_86c54[i].f30 & 0xf;
            }
            break;
        case 5:
            g_86c54[i].f28 = 7;
            break;
        case 6:
            g_86c54[i].f28 = 8;
            break;
        case 7:
            g_86c54[i].f28 = 9;
            if (g_86c54[i].f30 != 0) {
                g_86c54[i].f60 = g_86c54[i].f30 >> 4;
                g_86c54[i].f54 = g_86c54[i].f30 & 0xf;
            }
            break;
        case 9:
            x = g_86c54[i].f30;
            g_86c54[i].f08 = x << 8;
            if (g_86c54[i].f08 >= g_86c54[i].f14)
                g_86c54[i].f08 = 0;
            else
                g_86c54[i].f08 = x << 24;
            break;
        case 10:
            g_86c54[i].f28 = 5;
            break;
        case 11:
            g_86fc0 = 1;
            g_86fc4 = 0;
            if (g_86c54[i].f30 < g_86fb8->b18)
                g_86fc8 = g_86c54[i].f30;
            else
                g_86fc8 = g_86fb8->b18 - 1;
            break;
        case 12:
            g_86c54[i].f18 = g_86c54[i].f30 <= 0x40 ? g_86c54[i].f30 : 0x40;
            break;
        case 13:
            g_86fc0 = 1;
            g_86fc8 = g_86fb0 + 1;
            v = (g_86c54[i].f30 >> 4) * 10 + (g_86c54[i].f30 & 0xf);
            if (v <= 0x3f)
                g_86fc4 = v;
            else
                g_86fc4 = 0;
            if (g_86fc8 >= g_86fb8->b18)
                g_859c8 = 0;
            break;
        case 14:
            switch (g_86c54[i].f30 >> 4) {
            case 1:
                g_86c54[i].f20 -= g_86c54[i].f30 & 0xf;
                g_86c54[i].f10 = g_86f98 / g_86c54[i].f20;
                break;
            case 2:
                g_86c54[i].f20 += g_86c54[i].f30 & 0xf;
                g_86c54[i].f10 = g_86f98 / g_86c54[i].f20;
                break;
            case 3:
                g_86c54[i].f3c = g_86c54[i].f30 & 0xf;
                break;
            case 4:
                g_86c54[i].f50 = g_86c54[i].f30 & 0xf;
                break;
            case 5:
                v = g_86c54[i].f30 & 8;
                if (v > 7)
                    g_86fb8->samples[key].finetune = (g_86c54[i].f30 - 16) & 0xf;
                else
                    g_86fb8->samples[key].finetune = g_86c54[i].f30 & 0xf;
                break;
            case 6:
                v = g_86c54[i].f30 & 0xf;
                if (v == 0)
                    g_86fcc = g_86fa0;
                else {
                    if (g_86fd0 == 0)
                        g_86fd0 = v;
                    else
                        g_86fd0--;
                    if (g_86fd0 > 0) {
                        g_86fc0 = 1;
                        g_86fc4 = g_86fcc;
                        g_86fc8 = g_86fb0;
                    }
                }
                break;
            case 7:
                g_86c54[i].f64 = g_86c54[i].f30 & 0xf;
                break;
            case 9:
                g_86c54[i].f28 = 10;
                g_86c54[i].f2c = g_86c54[i].f30 & 0xf;
                break;
            case 10:
                g_86c54[i].f18 += g_86c54[i].f30 & 0xf;
                if (g_86c54[i].f18 > 0x40)
                    g_86c54[i].f18 = 0x40;
                break;
            case 11:
                g_86c54[i].f18 -= g_86c54[i].f30 & 0xf;
                if (g_86c54[i].f18 < 0)
                    g_86c54[i].f18 = 0;
                break;
            case 12:
                g_86c54[i].f28 = 4;
                g_86c54[i].f2c = g_86c54[i].f30 & 0xf;
                break;
            case 13:
                g_86c54[i].f1c = g_86c54[i].f30 & 0xf;
                break;
            case 14:
                g_86fd4 = g_86c54[i].f30 & 0xf;
                break;
            }
            break;
        case 15:
            if (g_86c54[i].f30 <= 0x1f)
                g_86fa8 = g_86c54[i].f30;
            else
                g_86fa4 = (g_86c54[i].f30 * 2) / 5;
            break;
        }
        g_86fb4 += 4;
    }
    g_86fa0++;
}
