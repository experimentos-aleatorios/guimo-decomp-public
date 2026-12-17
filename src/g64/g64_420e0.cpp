/* Readable C++ reconstruction of row 0x420e0 (748-B slice 0x420e0..0x423cc,
 * carrier src/g64/g64.c): world/level state constructor `t_420e0` (747 B)
 * followed by the 1-B leading character 'G' of the next slice's string pool
 * ("GUIMO\0" at 0x423cb).
 */

extern "C" {
extern void g_4bac(void *);
extern void g_37d0(void *, int);
extern const char g_420d0[];
}

inline void *operator new(unsigned int, void *p) { return p; }

struct Surface {
    char pad[0x2781c - 0x1f7a0];
    Surface() { g_4bac(this); }
};

struct Entry {
    char name[0x30];
};

struct Row408 {
    int cells[0x408 / 4];
};

struct World {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    Entry entries[106];              /* 0x0014..0x13f4 */
    int f13f4[106];                  /* 0x13f4..0x159c */
    int f159c[106];                  /* 0x159c..0x1744 */
    char pad_1744[0x31c4 - 0x1744];
    int f31c4;                       /* 0x31c4 */
    Row408 tab_a[106];               /* 0x31c8..0x1dd18 */
    Row408 tab_b[6];                 /* 0x1dd18..0x1f548 */
    char pad_1f548[0x1f55c - 0x1f548];
    int pow10[8];                    /* 0x1f55c..0x1f57c */
    int f1f57c;
    int f1f580;
    int f1f584;
    int f1f588;
    int f1f58c;
    int f1f590;
    int f1f594;
    int f1f598;
    int f1f59c;
    int f1f5a0;
    int f1f5a4;
    int f1f5a8;
    char pad_1f5ac[0x1f5c0 - 0x1f5ac];
    int f1f5c0;
    int f1f5c4;
    int f1f5c8;
    int f1f5cc;
    int f1f5d0;
    int f1f5d4;
    char pad_1f5d8[0x1f5e0 - 0x1f5d8];
    int f1f5e0;
    int f1f5e4;
    int f1f5e8;
    int f1f5ec;
    int f1f5f0;
    int f1f5f4;
    int f1f5f8;
    int f1f5fc;
    char pad_1f600[0x1f634 - 0x1f600];
    int f1f634;
    int f1f638;
    int f1f63c;
    int f1f640;
    char pad_1f644[0x1f654 - 0x1f644];
    int f1f654;
    int f1f658;
    int f1f65c;
    int f1f660;
    int f1f664;
    int f1f668;
    int f1f66c;
    int f1f670;
    int f1f674;
    char f1f678[0x100];              /* 0x1f678..0x1f778 */
    int f1f778;
    int f1f77c;
    int f1f780;
    int f1f784;
    int f1f788;
    int f1f78c;
    int f1f790;
    int f1f794;
    int f1f798;
    int f1f79c;
    Surface surface;                 /* 0x1f7a0..0x2781c */
    int f2781c;                      /* 0x2781c */
};

extern "C" {

void *t_420e0(World *w, int a1, int a2, int a3, int a4, int a5, int a6)
{
    int a, b, c, d;

    new (&w->surface) Surface();
    g_37d0(&w->surface, a6);

    w->f1f790 = a1;
    w->f1f794 = a2;
    w->f1f798 = a3;
    w->f1f79c = a4;
    w->f2781c = a5;

    w->pow10[0] = 1;
    for (a = 1; a <= 7; a++)
        w->pow10[a] = w->pow10[a - 1] * 10;

    w->f1f580 = 0;
    w->f1f584 = 0;
    w->f1f57c = 0;
    w->f1f5a8 = 0;
    w->f1f590 = 0;
    w->f1f594 = 0;
    w->f1f58c = 0;
    w->f1f59c = 0;
    w->f1f5a0 = 0;
    w->f1f598 = 0;
    w->f1f5c0 = 0;

    for (b = 0; b < 106; b++)
        for (c = 0; c < 100; c++)
            w->tab_a[b].cells[c] = 0;

    for (d = 0; d < 6; d++)
        for (c = 0; c < 256; c++)
            w->tab_b[d].cells[c] = 0;

    for (b = 0; b < 106; b++) {
        w->f13f4[b] = 0;
        w->entries[b].name[0] = 0;
    }

    w->f1f5c8 = 0;
    w->f1f5c4 = 0;
    w->f1f5e0 = 1;
    w->f1f5e4 = 0;
    w->f1f634 = 0;
    w->f1f638 = 0;
    w->f1f63c = 0;
    w->f1f640 = 0;
    w->f1f5ec = 0;
    w->f1f5fc = 3;
    w->f1f5f4 = 0;
    w->f1f5f8 = 1;

    for (a = 105; a >= 0; a--)
        w->f159c[a] = 0;

    w->f1f5a4 = 0;
    w->f1f65c = 0;
    w->f1f658 = 0;
    w->f1f654 = 0;
    w->f1f5f0 = 0;
    w->f8 = 0;
    w->f4 = 0;
    w->fc = 0;
    w->f10 = 1;
    w->f1f660 = 0;
    w->f1f664 = 0;
    w->f1f668 = -34;
    w->f1f674 = 0;
    w->f1f670 = 0;
    w->f1f66c = 0;
    w->f31c4 = 0;
    w->f1f5d4 = 1;

    w->f1f678[0] = g_420d0[0];

    w->f1f778 = 0;
    w->f1f780 = 0;
    w->f1f784 = 0;
    w->f1f77c = 1;
    w->f1f788 = 0;
    w->f1f78c = 0;

    return w;
}

extern const char tail_423cb[1] = { 'G' };

}
