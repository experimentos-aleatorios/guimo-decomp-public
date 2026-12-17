extern "C" {
extern int g_49dd0(void *);
extern void g_49df0(void *, int *, int *);
extern double g_68104(double);
extern void g_61cc(void *, int, int);
extern const double g_732ac[];
extern const double g_73dec[];
extern int g_7512c[];
extern int g_8512c;

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

typedef struct {
    char pad0[0x20];
    int f20;             /* 0x20 */
    char pad1[0xb4 - 0x24];
    int fb4;             /* 0xb4 */
} Obj;

typedef struct Node {
    char pad0[0x14];
    Obj *d;              /* 0x14 */
    struct Node *next;   /* 0x18 */
} Node;

typedef struct {
    char pad0[0x1f590];
    Node *p590;          /* 0x1f590 */
    char pad1[0x1f5d8 - 0x1f594];
    int x_d8;            /* 0x1f5d8 */
    int y_dc;            /* 0x1f5dc */
    int f_e0;            /* 0x1f5e0 */
    int f_e4;            /* 0x1f5e4 */
    char pad2[0x1f634 - 0x1f5e8];
    int f_634;           /* 0x1f634 */
    int f_638;           /* 0x1f638 */
    int f_63c;           /* 0x1f63c */
    int f_640;           /* 0x1f640 */
    char pad3[0x1f7a0 - 0x1f644];
    char buf[0x10];      /* 0x1f7a0 */
} S;

void t_48c20(S *b60)
{
    int sp34, sp30, sp2c, sp28;
    int tx, ty, dx1, dy1;
    int n, q;
    Obj *o1, *o2;
    int d1, d2;
    int cnt = 1;

    g_49dd0(b60);
    g_49df0(b60, &sp34, &sp30);

    if (b60->f_e0 == 1) {
        b60->x_d8 = sp34;
        b60->y_dc = sp30;
        b60->f_e0 = 0;
    }

    if (b60->f_e4 == 1) {
        int dx = (b60->x_d8 - sp34) / 16;
        int dy = (b60->y_dc - sp30) / 16;

        b60->x_d8 -= dx;
        b60->y_dc -= dy;

        if ((b60->x_d8 >> 7) == (sp34 >> 7) && (b60->y_dc >> 7) == (sp30 >> 7))
            b60->f_e4 = 0;
    } else {
        tx = b60->x_d8;
        ty = b60->y_dc;
        while (b60->p590 != 0) {
            n = 0;
            switch (b60->p590->d->f20) {
            case 3:
                o1 = b60->p590->d;
                n = 2;
                if (o1->fb4 != 6)
                    break;
            case 4:
                n = 4;
                break;
            case 5:
                o2 = b60->p590->d;
                n = 1;
                if (o2->fb4 != 6)
                    break;
            case 7:
            case 8:
                n = 3;
                break;
            case 2:
                n = 1;
                break;
            case 1:
            case 6:
                n = 2;
                break;
            case 0:
                n = 2;
                break;
            }
            if (n != 0) {
                g_49df0(b60, &sp2c, &sp28);
                d1 = (sp2c - sp34) >> 7;
                d2 = (sp28 - sp30) >> 7;
                if (((int)g_68104((double)(d1 * d1 + d2 * d2)) << 7) <= 0x6dff) {
                    tx += n * sp2c;
                    ty += n * sp28;
                    cnt += n;
                }
            }
            b60->p590 = b60->p590->next;
        }

        tx /= cnt;
        ty /= cnt;

        if (b60->x_d8 > tx) {
            dx1 = b60->x_d8 - tx;
            q = dx1 / 25;
            b60->x_d8 -= q;
        } else {
            dx1 = tx - b60->x_d8;
            q = dx1 / 25;
            b60->x_d8 += q;
        }

        if (b60->y_dc > ty) {
            dy1 = b60->y_dc - ty;
            q = dy1 / 25;
            b60->y_dc -= q;
        } else {
            dy1 = ty - b60->y_dc;
            q = dy1 / 25;
            b60->y_dc += q;
        }

        if (b60->x_d8 > sp34) {
            dx1 = b60->x_d8 - sp34;
            if (dx1 > 0x1900)
                b60->x_d8 = sp34 + 0x1900;
        } else {
            dx1 = sp34 - b60->x_d8;
            if (dx1 > 0x1900)
                b60->x_d8 = sp34 - 0x1900;
        }

        if (b60->y_dc > sp30) {
            dy1 = b60->y_dc - sp30;
            if (dy1 > 0x1900)
                b60->y_dc = sp30 + 0x1900;
        } else {
            dy1 = sp30 - b60->y_dc;
            if (dy1 > 0x1900)
                b60->y_dc = sp30 - 0x1900;
        }
    }

    tx = b60->x_d8;
    ty = b60->y_dc;
    if (tx - 0x5000 >= 0)
        tx -= 0x5000;
    else
        tx = 0;

    if (ty - 0x2f80 >= 0)
        ty -= 0x3000;
    else
        ty = 0;
    if (b60->f_634 > 0 || b60->f_63c > 0) {
        if (b60->f_634 > 0) {
            if (b60->f_634 > 300)
                b60->f_634 = 300;
            b60->f_634--;
            b60->f_63c += 0x20;
        } else {
            b60->f_63c -= 0x40;
        }
        b60->f_638 += 0x14;
        if (b60->f_638 > 0x167)
            b60->f_638 = 0;
        tx += (int)(g_732ac[b60->f_638] * b60->f_63c);
        ty += (int)(g_73dec[b60->f_638] * b60->f_63c);
    }

    if (b60->f_640 > 0) {
        if (b60->f_640 > 100)
            b60->f_640 = 100;
        tx += RAND_12C() % (b60->f_640 << 6) - (b60->f_640 << 5);
        ty += RAND_12C() % (b60->f_640 << 6) - (b60->f_640 << 5);
        b60->f_640--;
    }

    g_61cc(b60->buf, tx, ty);
}
}
