/* Readable C++ reconstruction of row 0x49ac0 (320-B slice 0x49ac0..0x49c00,
 * carrier src/g64/g64.c): append sprite bbox node to world list f1f58c/f1f594.
 */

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
    char pad0[0x1f58c];
    struct guimo_node *f1f58c;
    struct guimo_node *f1f590;
    struct guimo_node *f1f594;
};

extern "C" {
extern void *g_667c0(int);
}

extern "C" void t_49ac0(struct guimo_world *w, struct guimo_sprite *s)
{
    int x1, y1, x2, y2;
    struct guimo_node *n;

    n = (struct guimo_node *)g_667c0(sizeof(struct guimo_node));
    if (w->f1f58c == 0) {
        w->f1f58c = w->f1f594 = n;
        n->prev = 0;
        w->f1f58c->next = 0;
    } else {
        w->f1f594->next = n;
        n->prev = w->f1f594;
        n->next = 0;
        w->f1f594 = n;
    }
    n->s = s;
    s->get_bbox(x1, y1, x2, y2);
    n->x1 = x1;
    n->y1 = y1;
    n->x2 = x2;
    n->y2 = y2;
}

__asm__(".align 4");
