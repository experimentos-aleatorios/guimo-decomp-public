/* Readable C++ reconstruction of row 0x4a510 (448-B slice 0x4a510..0x4a6d0,
 * carrier src/g64/g64.c): unlink current actor node from active list and move
 * actor to graveyard/recycled list (or destroy immediately if type == 9).
 *
 * Compiled with pinned GCC 2.7.2.1 cc1plus (`extern "C"`) and default `--tu g64`
 * flags (no EXTRA_FLAGS).  Zero volatile, zero inline-asm barriers, zero
 * register pins, zero `_g_0`.  Trailing `__asm__(".align 4");` reproduces the
 * 7-B `.align 4` multi-byte `lea` tail pad (`0x4a6c9..0x4a6cf`) that originally
 * aligned the following function (`0x4a6d0`) in the carrier TU.
 */

extern "C" {
extern void g_4b600(void *, void *);
extern void *g_667c0(int);
extern void g_1add0(void *, int);
extern void g_6679c(void *);
}

struct Actor {
    char pad0[0x20];
    int f20;            /* 0x20 */
    int f24;            /* 0x24 */
    char pad1[0x58 - 0x28];
    int f58;            /* 0x58 */
};

struct Node {
    Node *prev;         /* 0x00 */
    int x1;             /* 0x04 */
    int y1;             /* 0x08 */
    int x2;             /* 0x0c */
    int y2;             /* 0x10 */
    Actor *data;        /* 0x14 */
    Node *next;         /* 0x18 */
};

struct World {
    char pad0[0x159c];
    int f159c[106];            /* 0x159c */
    char pad1[0x1f57c - 0x1744];
    Node *f1f57c;              /* 0x1f57c */
    Node *f1f580;              /* 0x1f580 */
    Node *f1f584;              /* 0x1f584 */
    char pad2[0x1f5a4 - 0x1f588];
    int f1f5a4;                /* 0x1f5a4 */
    Node *f1f5a8;              /* 0x1f5a8 */
    Node *f1f5ac;              /* 0x1f5ac */
    char pad3[0x1f670 - 0x1f5b0];
    int f1f670;                /* 0x1f670 */
};

extern "C" void t_4a510(World *w)
{
    Node *next_cur = 0;
    Node *tmp;

    w->f159c[w->f1f580->data->f24]--;

    if (w->f1f580->data->f24 == 0x38)
        g_4b600(w, w->f1f580->data);

    if (w->f1f580->prev != 0)
        w->f1f580->prev->next = w->f1f580->next;
    else
        w->f1f57c = w->f1f580->next;

    if (w->f1f580->next != 0) {
        w->f1f580->next->prev = w->f1f580->prev;
        next_cur = w->f1f580->next;
    } else {
        w->f1f584 = w->f1f584->prev;
    }

    if (w->f1f580->data->f20 == 5)
        w->f1f670 += w->f1f580->data->f58;

    Actor *a = w->f1f580->data;
    if (a->f20 != 9) {
        if (w->f1f5a8 == 0) {
            w->f1f5a8 = w->f1f5ac = (Node *)g_667c0(sizeof(Node));
            w->f1f5ac->data = a;
            w->f1f5ac->prev = w->f1f5a8->next = 0;
        } else {
            tmp = (Node *)g_667c0(sizeof(Node));
            tmp->data = a;
            w->f1f5ac->next = tmp;
            tmp->prev = w->f1f5ac;
            tmp->next = 0;
            w->f1f5ac = tmp;
        }
        if (w->f1f5a4 <= 49) {
            w->f1f5a4++;
        } else {
            w->f1f5a8->next->prev = 0;
            tmp = w->f1f5a8;
            w->f1f5a8 = tmp->next;
            if (tmp->data != 0)
                g_1add0(tmp->data, 3);
            g_6679c(tmp);
        }
    } else {
        if (a != 0)
            g_1add0(a, 3);
    }

    g_6679c(w->f1f580);
    w->f1f580 = next_cur;
}

__asm__(".align 4");
