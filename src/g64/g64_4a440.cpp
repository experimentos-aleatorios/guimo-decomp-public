/* Readable C++ reconstruction of row 0x4a440 (208-B slice 0x4a440..0x4a510,
 * carrier src/g64/g64.c): draw actors in 3 layer passes (type 1, other, type 9)
 * walking backwards from tail `w->f1f594` via `prev`.
 */

extern "C" {
extern void g_a070(void *, void *);
}

struct Actor {
    char pad0[0x20];
    int f20;            /* 0x20 */
};

struct Node {
    Node *prev;         /* 0x00 */
    char pad0[0x14 - 0x04];
    Actor *data;        /* 0x14 */
};

struct World {
    char pad0[0x1f590];
    Node *f1f590;       /* 0x1f590 */
    Node *f1f594;       /* 0x1f594 */
};

extern "C" void t_4a440(World *w, void *dst)
{
    for (w->f1f590 = w->f1f594; w->f1f590 != 0; w->f1f590 = w->f1f590->prev) {
        if (w->f1f590->data->f20 == 1)
            g_a070(w->f1f590->data, dst);
    }

    for (w->f1f590 = w->f1f594; w->f1f590 != 0; w->f1f590 = w->f1f590->prev) {
        if (w->f1f590->data->f20 != 1 && w->f1f590->data->f20 != 9)
            g_a070(w->f1f590->data, dst);
    }

    for (w->f1f590 = w->f1f594; w->f1f590 != 0; w->f1f590 = w->f1f590->prev) {
        if (w->f1f590->data->f20 == 9)
            g_a070(w->f1f590->data, dst);
    }
}

__asm__(".align 4");
