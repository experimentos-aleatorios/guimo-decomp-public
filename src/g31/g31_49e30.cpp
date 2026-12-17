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
    char pad00[0x20];
    int type20;
    int id24;
    char pad28[0x18];
    int screen_x;
    int screen_y;
    char pad48[0x18];
    struct guimo_bank *b60;
    int state64;
    int frame68;
    char pad6c[0x38];
    int state_a4;
    char padA8[0x20];
    unsigned char w_c8;
    unsigned char h_c9;
    char padCA[0xe2];
    int yoff_1ac;
    char pad1B0[0xc];

    virtual int step();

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
    char pad0[0x1f57c];
    struct guimo_node *f1f57c;
    struct guimo_node *f1f580;
    struct guimo_node *f1f584;
    int f1f588;
    struct guimo_node *f1f58c;
    struct guimo_node *f1f590;
    struct guimo_node *f1f594;
    struct guimo_node *f1f598;
    struct guimo_node *f1f59c;
    struct guimo_node *f1f5a0;
    char pad1f5a4[0x20];
    int f1f5c4;
    int f1f5c8;
    char pad1f5cc[0x18];
    int f1f5e4;
    char pad1f5e8[0x48];
    int f1f630;
    char pad1f634[0x158];
    int f1f78c;
    char pad1f790[0x8];
    int *f1f798;
    char pad1f79c[0x62c];
    unsigned short f1fdc8;
    unsigned short f1fdca;
};

extern "C" {
extern unsigned char g_8518c;
extern void g_65e80(int, void *, void *, void *, void *, void *, void *);
extern void g_49c00(void *, void *);
extern void g_4a510(void *);
extern void g_6679c(void *);
}

extern "C" void t_49e30(struct guimo_world *p)
{
    int a0, a1, a2, a3, a4, a5;
    int x1, y1, x2, y2;
    int bx1, bx2, by1, by2;
    struct guimo_node *c, *d;

    if (p->f1f5c8 == 1) {
        if (p->f1f78c != 0 && p->f1f78c % 0x258 == 0) {
            if ((p->f1f57c->s->type20 == 3 || p->f1f57c->s->type20 == 0) &&
                p->f1f57c->s->id24 != 0xf &&
                p->f1f57c->s->id24 != 0x20 &&
                p->f1f57c->s->id24 != 0x52 &&
                p->f1f57c->s->id24 != 0x61 &&
                p->f1f57c->s->id24 != 0x63 &&
                p->f1f57c->s->id24 != 0x5c &&
                p->f1f57c->s->id24 != 0x68) {
                c = p->f1f584;
                while (c != 0) {
                    if ((c->s->type20 == 3 || c->s->type20 == 0) &&
                        c->s->id24 != 0xf &&
                        c->s->id24 != 0x20 &&
                        c->s->id24 != 0x52 &&
                        c->s->id24 != 0x61 &&
                        c->s->id24 != 0x63 &&
                        c->s->id24 != 0x5c &&
                        c->s->id24 != 0x68)
                        break;
                    c = c->prev;
                }
            } else {
                c = 0;
            }
            if (c != 0 && p->f1f57c != c && c->prev != 0) {
                c->prev->next = c->next;
                if (c->next != 0)
                    c->next->prev = c->prev;
                else
                    p->f1f584 = c->prev;
                c->prev = 0;
                c->next = p->f1f57c;
                p->f1f57c->prev = c;
                p->f1f57c = c;
                p->f1f5e4 = 1;
            }
        }
        p->f1f78c++;
    }

    p->f1f580 = p->f1f57c;
    p->f1f59c = 0;
    p->f1f5a0 = 0;
    p->f1f598 = 0;

    if (*p->f1f798 == 1)
        g_65e80(1, &a0, &a1, &a2, &a3, &a4, &a5);

    if (g_8518c == 1 && p->f1f5c8 == 0 && p->f1f630 != 0)
        p->f1f57c->s->state_a4 = 6;

    bx1 = p->f1f57c->x1 - 102400;
    bx2 = p->f1f57c->x2 + 102400;
    by1 = p->f1f57c->y1 - 76800;
    by2 = p->f1f57c->y2 + 76800;

    if (p->f1f580->s->step() == 0) {
        p->f1f5e4 = 1;
        p->f1f78c = 0;
        g_4a510(p);
        p->f1f5c8 = 1;
        bx1 = p->f1f57c->x1 - 102400;
        bx2 = p->f1f57c->x2 + 102400;
        by1 = p->f1f57c->y1 - 76800;
        by2 = p->f1f57c->y2 + 76800;
    } else {
        g_49c00(p, p->f1f580->s);
        p->f1f580->s->get_bbox(x1, y1, x2, y2);
        p->f1f580->x1 = x1;
        p->f1f580->y1 = y1;
        p->f1f580->x2 = x2;
        p->f1f580->y2 = y2;
        p->f1f580 = p->f1f580->next;
    }

    if (bx1 < 0) {
        bx2 -= bx1;
        bx1 = 0;
    }
    if (bx2 >= (p->f1fdc8 << 11)) {
        bx1 -= bx2 - (p->f1fdc8 << 11);
        bx2 = (p->f1fdc8 << 11) - 1;
    }
    if (by1 < 0) {
        by2 -= by1;
        by1 = 0;
    }
    if (by2 >= (p->f1fdca << 11)) {
        by1 -= by2 - (p->f1fdca << 11);
        by2 = (p->f1fdca << 11) - 1;
    }

    while (p->f1f580 != 0) {
        if (p->f1f580->s->type20 == 1 ||
            (p->f1f580->x2 >= bx1 && p->f1f580->x1 <= bx2 &&
             p->f1f580->y2 >= by1 && p->f1f580->y1 <= by2)) {
            if (p->f1f580->s->step() != 0) {
                g_49c00(p, p->f1f580->s);
                p->f1f580->s->get_bbox(x1, y1, x2, y2);
                p->f1f580->x1 = x1;
                p->f1f580->y1 = y1;
                p->f1f580->x2 = x2;
                p->f1f580->y2 = y2;
                p->f1f580 = p->f1f580->next;
            } else {
                g_4a510(p);
            }
        } else {
            if (p->f1f580->s->id24 == 0x38 || p->f1f580->s->type20 == 2 || p->f1f580->s->type20 == 9)
                g_4a510(p);
            else
                p->f1f580 = p->f1f580->next;
        }
    }

    p->f1f590 = p->f1f58c;
    while (p->f1f590 != 0) {
        d = p->f1f590;
        p->f1f590 = d->next;
        g_6679c(d);
    }
    p->f1f590 = 0;
    p->f1f594 = 0;
    p->f1f58c = 0;
    p->f1f58c = p->f1f598;
    p->f1f594 = p->f1f5a0;
    p->f1f590 = p->f1f59c;
    p->f1f5c4++;
}

__asm__(".align 4");
