/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* row 0x4bb0 (true function entry 0x4bac) -- readable reconstruction, MEASURED.
 *
 * The layout slice 0x4bb0..0x50fc (1,356 B, G61_004D.O from s73_gapfill) starts
 * FOUR bytes into census function 0x4bac..0x50fc (1,360 B):
 *   0x4bac..0x4bb0: 55 89 e5 56       (push %ebp; mov %esp,%ebp; push %esi)
 *   0x4bb0..0x50fc: 53 8b 5d 08 ...   (push %ebx; mov 0x8(%ebp),%ebx; ...)
 * The 4-byte prologue 0x4bac..0x4bb0 sits in the tail of G75_000C.O (_t_4ba8,
 * 0x4ba8..0x4bb0 in src/g75/g75.c).
 *
 * Compiled with src/g61's flag chain plus -fno-omit-frame-pointer, this file
 * emits a 1,360-B .text section matching the complete function 0x4bac..0x50fc
 * with 0/1,360 masked differing bytes, and .text[4:1360] matches the 1,356-B
 * probe slice 0x4bb0..0x50fc with 0/1,356 masked differing bytes.
 */
extern int g_7512c[];
extern int g_8512c;
extern void g_3450(void *);

#define RND() (g_8512c <= 0x3fff ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

typedef struct {
    char pad0[0x60c];
    int f60c;
    char pad1[0x624 - 0x610];
    int f624;
    int pad624;
    int f62c;
    char pad2[0x634 - 0x630];
    int f634[10];
    char pad3[0x3eb0 - 0x65c];
    int f3eb0;
    int f3eb4;
    char pad4[0x7bb0 - 0x3eb8];
    int x1[4];
    int y1[4];
    int z1[4];
    int f7be0;
    int f7be4;
    int f7be8;
    char pad5[0x7c1c - 0x7bec];
    int f7c1c;
    int x2[4];
    int y2[4];
    int z2[4];
    char pad6[0x7c7c - 0x7c50];
    int x3[3];
    int d3a[3];
    int y3[3];
    int d3b[3];
    int z3[3];
    int pad7[1];
    int f7cbc;
    char pad8[0x7cd8 - 0x7cc0];
    int x4[2];
    int d4a[2];
    int y4[2];
    int d4b[2];
    int z4[2];
    int pad9a[1];
    int f7d04;
    char pad9[0x7d18 - 0x7d08];
    int x5[2];
    int d5a[2];
    int y5[2];
    int d5b[2];
    int z5[2];
    int pad10a[1];
    int f7d44;
    char pad10[0x7d78 - 0x7d48];
    int f7d78;
} G61;

G61 *t_4bb0(G61 *p)
{
    int i;

    g_3450(p);
    p->f624 = 0;
    p->f62c = 0;
    p->f3eb0 = 0;
    p->f3eb4 = 0;
    p->f7d78 = 0;
    for (i = 9; i >= 0; i--)
        p->f634[i] = 0;
    p->f60c = 0x150;

    for (i = 0; i <= 3; i++) {
        p->x1[i] = RND() % p->f60c << 7;
        p->y1[i] = RND() % 200 << 7;
        p->z1[i] = 0;
    }
    p->f7be4 = 0x80;
    p->f7be0 = 0x80;
    p->f7c1c = 0;
    p->f7be8 = 0;

    for (i = 0; i <= 3; i++) {
        p->x2[i] = RND() % p->f60c;
        p->y2[i] = RND() % 200;
        p->z2[i] = 0;
    }
    p->f7cbc = 7;

    for (i = 0; i <= 2; i++) {
        p->x3[i] = RND() % p->f60c;
        p->y3[i] = RND() % 200;
        if (p->x3[i] > (p->f60c >> 1))
            p->d3a[i] = -1;
        else
            p->d3a[i] = 1;
        if (p->y3[i] > 0x64)
            p->d3b[i] = -1;
        else
            p->d3b[i] = 1;
        if (p->d3b[i] == 0)
            p->d3b[i] = -1;
        p->z3[i] = 0;
    }
    p->f7d04 = 7;

    for (i = 0; i <= 1; i++) {
        p->x4[i] = RND() % p->f60c;
        p->y4[i] = RND() % 200;
        if (p->x4[i] > (p->f60c >> 1))
            p->d4a[i] = -1;
        else
            p->d4a[i] = 1;
        if (p->y4[i] > 0x64)
            p->d4b[i] = -1;
        else
            p->d4b[i] = 1;
        if (p->d4b[i] == 0)
            p->d4b[i] = -1;
        p->z4[i] = 0;
    }
    p->f7d44 = 7;

    for (i = 0; i <= 1; i++) {
        p->x5[i] = RND() % p->f60c;
        p->y5[i] = RND() % 200;
        if (p->x5[i] > (p->f60c >> 1))
            p->d5a[i] = -1;
        else
            p->d5a[i] = 1;
        if (p->y5[i] > 0x64)
            p->d5b[i] = -1;
        else
            p->d5b[i] = 1;
        if (p->d5b[i] == 0)
            p->d5b[i] = -1;
        p->z5[i] = 0;
    }
    return p;
}
