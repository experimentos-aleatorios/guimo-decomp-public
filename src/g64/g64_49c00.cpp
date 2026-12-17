/* Readable C++ reconstruction of row 0x49c00 (320-B slice 0x49c00..0x49d40,
 * carrier src/g64/g64.c): append sprite node with bounding box to world list
 * (f1f598/f1f5a0).
 */

extern "C" {
extern void *g_667c0(int);
}

struct guimo_pad4 {
    unsigned char f1f4;
    unsigned char f1f5;
    unsigned char f1f6;
    unsigned char f1f7;
};

struct guimo_bank {
    char pad000[0x1f4];
    struct guimo_pad4 p[1];
};

struct guimo_sprite {
    char pad00[0x40];
    int screen_x;
    int screen_y;
    char pad48[0x18];
    struct guimo_bank *b60;
    int state64;
    int frame68;
    char pad6c[0x5c];
    unsigned char w_c8;
    unsigned char h_c9;
    char padCA[0xe2];
    int yoff_1ac;

    inline void get_bbox(int &x1, int &y1, int &x2, int &y2) {
        x1 = (b60->p[frame68].f1f5 << 7) + screen_x;
        y1 = ((b60->p[frame68].f1f6 + yoff_1ac) << 7) + screen_y;
        int w = w_c8;
        int r = b60->p[frame68].f1f4 + 1;
        x2 = ((w - r) << 7) + screen_x;
        int h = h_c9;
        int b = b60->p[frame68].f1f7 + 1;
        y2 = ((h - b) << 7) + screen_y;
    }
};

struct guimo_node {
    struct guimo_node *prev;
    int x1;
    int y1;
    int x2;
    int y2;
    struct guimo_sprite *s;
    struct guimo_node *next;
};

struct guimo_world {
    char pad0[0x1f598];
    struct guimo_node *f1f598;
    struct guimo_node *f1f59c;
    struct guimo_node *f1f5a0;
};

extern "C" void t_49c00(struct guimo_world *w, struct guimo_sprite *s)
{
    int x1, y1, x2, y2;
    struct guimo_node *n;

    n = (struct guimo_node *)g_667c0(sizeof(struct guimo_node));
    if (w->f1f598 == 0) {
        w->f1f598 = w->f1f5a0 = n;
        n->prev = 0;
        w->f1f598->next = 0;
    } else {
        w->f1f5a0->next = n;
        n->prev = w->f1f5a0;
        n->next = 0;
        w->f1f5a0 = n;
    }
    n->s = s;
    s->get_bbox(x1, y1, x2, y2);
    n->x1 = x1;
    n->y1 = y1;
    n->x2 = x2;
    n->y2 = y2;
}

__asm__(".align 4");
