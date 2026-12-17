/* Readable C++ reconstruction of row 0x4a6d0 (544-B slice 0x4a6d0..0x4a8f0,
 * carrier src/g64/g64.c): level teardown / entity & sprite cleanup `t_4a6d0`.
 *
 * Compiled with pinned GCC 2.7.2.1 cc1plus (`extern "C"`) and default `--tu g64`
 * flags (`src/g25/gcc.opt` + B1, no EXTRA_FLAGS).  Zero volatile, zero inline
 * asm barriers, zero register pins, zero `_g_0`.  Trailing `__asm__(".align 4");`
 * reproduces the 14-B `.align 4` multi-byte `lea` tail pad (0x4a8e2..0x4a8ef)
 * that originally aligned the following function in the carrier TU.
 */

extern "C" {
extern void g_4b600(void *, void *);
extern void g_1add0(void *, int);
extern void g_6679c(void *);
extern void g_4b490(void *);
}

struct Actor {
    char pad0[0x20];
    int f20;            /* 0x20 */
    int f24;            /* 0x24 */
    char pad1[0x58 - 0x28];
    int f58;            /* 0x58 */
};

struct Node {
    char pad0[0x14];
    Actor *data;        /* 0x14 */
    Node *next;         /* 0x18 */
};

struct Cfg {
    char pad0[0x14];
    int mode;           /* 0x14 */
};

struct Row408 {
    void *cells[0x408 / 4];
};

struct World {
    char pad0[0x31c8];
    Row408 tab_a[106];     /* 0x31c8..0x1dd18 (stride 0x408) */
    char pad1[0x1f57c - 0x1dd18];
    Node *f1f57c;          /* 0x1f57c */
    Node *f1f580;          /* 0x1f580 */
    Node *f1f584;          /* 0x1f584 */
    char pad2[0x1f58c - 0x1f588];
    Node *f1f58c;          /* 0x1f58c */
    Node *f1f590;          /* 0x1f590 */
    Node *f1f594;          /* 0x1f594 */
    Node *f1f598;          /* 0x1f598 */
    Node *f1f59c;          /* 0x1f59c */
    Node *f1f5a0;          /* 0x1f5a0 */
    char pad3[0x1f5a8 - 0x1f5a4];
    Node *f1f5a8;          /* 0x1f5a8 */
    char pad4[0x1f5e8 - 0x1f5ac];
    Cfg *f1f5e8;           /* 0x1f5e8 */
    char pad5[0x1f5f0 - 0x1f5ec];
    int f1f5f0;            /* 0x1f5f0 */
    char pad6[0x1f630 - 0x1f5f4];
    int f1f630;            /* 0x1f630 */
    char pad7[0x1f670 - 0x1f634];
    int f1f670;            /* 0x1f670 */
};

extern "C" void t_4a6d0(World *w)
{
    int i, j;

    w->f1f580 = w->f1f57c;
    if (w->f1f580 != 0) {
        do {
            if (w->f1f580->data->f24 == 0x38)
                g_4b600(w, w->f1f580->data);
            if (w->f1f580->data->f20 == 5)
                w->f1f670 += w->f1f580->data->f58;
            if (w->f1f580->data != 0)
                g_1add0(w->f1f580->data, 3);
            Node *tmp = w->f1f580;
            w->f1f580 = tmp->next;
            g_6679c(tmp);
        } while (w->f1f580 != 0);
    }

    w->f1f580 = w->f1f5a8;
    if (w->f1f580 != 0) {
        do {
            if (w->f1f580->data != 0)
                g_1add0(w->f1f580->data, 3);
            Node *tmp = w->f1f580;
            w->f1f580 = tmp->next;
            g_6679c(tmp);
        } while (w->f1f580 != 0);
    }

    w->f1f590 = w->f1f58c;
    if (w->f1f590 != 0) {
        do {
            Node *tmp = w->f1f590;
            w->f1f590 = tmp->next;
            g_6679c(tmp);
        } while (w->f1f590 != 0);
    }

    w->f1f590 = 0;
    w->f1f594 = 0;
    w->f1f58c = 0;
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

    if (w->f1f5f0 == 0) {
        for (i = 0; i < 106; i++) {
            for (j = 0; j < 100; j++) {
                if (w->tab_a[i].cells[j] != 0) {
                    g_6679c(w->tab_a[i].cells[j]);
                    w->tab_a[i].cells[j] = 0;
                }
            }
        }
    }

    if (w->f1f5e8->mode == 3 && w->f1f630 != 0)
        g_4b490(w);
}

__asm__(".align 4");
