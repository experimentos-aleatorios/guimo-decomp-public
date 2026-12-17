/* Reconstruction of 0x5d830 (row 80 B, src/g64/g64.c).
 * p lives in %ebx across three setter calls; then three scalar fields and the
 * 512-entry tail array are cleared.  The compiler strength-reduces the
 * ascending zero-fill into the dec/jns loop seen in the target.
 */
struct row5d830 {
    int f0, f1, f2, f3, f4, f5, f6;
    int p[512];
};

extern void g_5d940(void *, int);
extern void g_5d9e0(void *, int);
extern void g_5dbc0(void *, int);

struct row5d830 *t_5d830(struct row5d830 *p)
{
    int i;

    g_5d940(p, 0xac44);
    g_5d9e0(p, 100);
    g_5dbc0(p, 100);
    p->f2 = 0;
    p->f6 = 0;
    p->f1 = 0;
    for (i = 0; i < 512; i++)
        p->p[i] = 0;
    return p;
}
