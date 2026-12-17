/* Readable C++ reconstruction of row 0x499e0 (224-B slice 0x499e0..0x49ac0,
 * carrier src/g64/g64.c): append actor to world graveyard/recycled list
 * (f1f5a8/f1f5ac) and evict oldest entry once count (f1f5a4) exceeds 49.
 */

extern "C" {
extern void *g_667c0(int);
extern void g_1add0(void *, int);
extern void g_6679c(void *);
}

struct Actor;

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
    char pad0[0x1f5a4];
    int f1f5a4;         /* 0x1f5a4 */
    Node *f1f5a8;       /* 0x1f5a8 */
    Node *f1f5ac;       /* 0x1f5ac */
};

extern "C" void t_499e0(World *w, Actor *a)
{
    Node *tmp;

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
}

__asm__(".align 4");
