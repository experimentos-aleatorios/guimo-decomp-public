/* Readable C++ reconstruction of row 0x4b160 (592-B slice 0x4b160..0x4b3b0,
 * carrier src/g64/g64.c): level restart/reset routine `t_4b160`.
 *
 * Compiled with pinned GCC 2.7.2.1 cc1plus (`extern "C"`) and default `--tu g64`
 * flags (`src/g25/gcc.opt` + B1, no EXTRA_FLAGS).  Zero volatile, zero inline
 * asm, zero register pins, zero `_g_0`.  The 3-B tail pad `lea 0x0(%esi),%esi`
 * at 0x4b3ad..0x4b3af is emitted naturally by cc1plus's trailing `.align 4,0x90`.
 *
 * Note on `init_actors`: matches the inlined copy of `0x49da0` (walk `f1f57c`
 * list and invoke `g_49ac0(w, node->data)`), which in the original TU was
 * defined earlier in the same file and auto-inlined by `-O3`.
 */

extern "C" {
extern void g_5da90(void *);
extern void g_4a6d0(void *);
extern int  g_42660(void *);
extern void g_4550(void *, int);
extern void g_4220(void *);
extern void g_3890(void *, int);
extern void g_5dab0(void *);
extern void g_57c4c(void *);
extern void g_5daf0(void *, int);
extern void g_5d990(void *);
extern void g_5d9e0(void *, int);
extern void g_49ac0(void *, void *);
extern void g_48c20(void *);
extern int  g_654f8(void);
extern void g_5efc(void *);
extern void g_4770(void *);
extern const char g_420d0[];
}

struct Node {
    char pad0[0x14];
    void *data;
    Node *next;
};

struct Cfg {
    char pad0[0x8];
    int music;
};

struct World {
    char pad0[0x159c];
    int f159c[106];                   /* 0x159c..0x1744 */
    char pad1[0x1f57c - 0x1744];
    Node *f1f57c;                     /* 0x1f57c */
    char pad2[0x1f5a4 - 0x1f580];
    int f1f5a4;                       /* 0x1f5a4 */
    char pad3[0x1f5b0 - 0x1f5a8];
    int f1f5b0;                       /* 0x1f5b0 */
    int f1f5b4;                       /* 0x1f5b4 */
    int f1f5b8;                       /* 0x1f5b8 */
    int f1f5bc;                       /* 0x1f5bc */
    float f1f5c0;                     /* 0x1f5c0 */
    int f1f5c4;                       /* 0x1f5c4 */
    int f1f5c8;                       /* 0x1f5c8 */
    int f1f5cc;                       /* 0x1f5cc */
    int f1f5d0;                       /* 0x1f5d0 */
    int f1f5d4;                       /* 0x1f5d4 */
    char pad4[0x1f5e0 - 0x1f5d8];
    int f1f5e0;                       /* 0x1f5e0 */
    int f1f5e4;                       /* 0x1f5e4 */
    Cfg *f1f5e8;                      /* 0x1f5e8 */
    int f1f5ec;                       /* 0x1f5ec */
    int f1f5f0;                       /* 0x1f5f0 */
    char pad5[0x1f634 - 0x1f5f4];
    int f1f634;                       /* 0x1f634 */
    int f1f638;                       /* 0x1f638 */
    int f1f63c;                       /* 0x1f63c */
    int f1f640;                       /* 0x1f640 */
    char pad6[0x1f660 - 0x1f644];
    int f1f660;                       /* 0x1f660 */
    int f1f664;                       /* 0x1f664 */
    int f1f668;                       /* 0x1f668 */
    int f1f66c;                       /* 0x1f66c */
    int f1f670;                       /* 0x1f670 */
    int f1f674;                       /* 0x1f674 */
    char f1f678[0x100];               /* 0x1f678..0x1f778 */
    int f1f778;                       /* 0x1f778 */
    int f1f77c;                       /* 0x1f77c */
    int f1f780;                       /* 0x1f780 */
    int f1f784;                       /* 0x1f784 */
    int f1f788;                       /* 0x1f788 */
    int f1f78c;                       /* 0x1f78c */
    char pad7[0x1f79c - 0x1f790];
    void *f1f79c;                     /* 0x1f79c */
    char surface[0x2781c - 0x1f7a0];  /* 0x1f7a0..0x2781c */
    void *f2781c;                     /* 0x2781c */
};

static inline void init_actors(World *w)
{
    Node *node = w->f1f57c;
    while (node != 0) {
        g_49ac0(w, node->data);
        node = node->next;
    }
}

extern "C" int t_4b160(World *w)
{
    int i;

    g_5da90(w->f1f79c);
    w->f1f5f0 = 1;
    w->f1f5c8 = 0;
    w->f1f5e0 = 1;
    w->f1f5e4 = 0;
    w->f1f78c = 0;

    for (i = 0; i < 106; i++)
        w->f159c[i] = 0;

    g_4a6d0(w);
    w->f1f5a4 = 0;
    w->f1f634 = 0;
    w->f1f638 = 0;
    w->f1f63c = 0;
    w->f1f640 = 0;
    w->f1f5c4 = 0;

    if (g_42660(w) != 1)
        return 3;

    g_4550(w->surface, 1);
    g_4220(w->surface);
    g_3890(w->surface, 0);
    g_5dab0(w->f1f79c);
    g_57c4c(w->f2781c);
    g_5daf0(w->f1f79c, 0);
    g_5d990(w->f1f79c);
    g_5d9e0(w->f1f79c, w->f1f5e8->music);

    init_actors(w);

    g_48c20(w);
    w->f1f5f0 = 0;

    w->f1f5b4 = w->f1f5b8 = g_654f8();
    w->f1f5b0 = 0;
    w->f1f5cc = w->f1f5b4;

    w->f1f5b8 = g_654f8();
    w->f1f5b4 = w->f1f5b8 - 1;
    w->f1f5b0 = (int)w->f1f5c0;

    w->f1f660 = 0;
    w->f1f664 = 0;
    w->f1f668 = -34;
    w->f1f674 = 0;
    w->f1f670 = 0;
    w->f1f66c = 0;

    g_5efc(w->surface);
    g_4770(w->surface);

    w->f1f5d4 = 1;
    w->f1f678[0] = g_420d0[0];
    w->f1f778 = 0;
    w->f1f780 = 0;
    w->f1f784 = 0;
    w->f1f77c = 1;

    return 1;
}
