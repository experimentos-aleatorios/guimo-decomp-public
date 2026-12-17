/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Row 0x47b0..0x4a30 (640 B, src/g64/g64.c carrier) -- palette fade-toward-target
 * step (`t_47b0`, 0x47b0..0x4961) and `.WAL` image loader (`t_4970`, 0x4970..0x4a2d)
 * with its in-.text format string `"%s.WAL"` at 0x4962..0x4968.
 *
 * Compiled as C++ (`-x c++`, triggered by `extern "C"`) under the g25/g64 flag
 * chain plus `-fno-omit-frame-pointer`:
 *   built 640 B target 640 B; compared 640 B after call-mask, 1 DIR32 reloc(s)
 *   applied, differing: 0; lawcheck.py --strict-code CLEAN.
 */
#include <pc.h>

extern "C" {

extern int g_67bfc(void *buf, const void *fmt, ...);
extern int g_21e0(void *h, void *name, void *w, void *h2);
extern int g_1f60(void *h, void *name, void *dst, int mode, int size);
extern void *g_667b0(int size);
extern void g_6679c(void *p);

struct RGB {
    unsigned char r, g, b;
};

struct G64 {
    void *fh;                       /* +0x000 file handle */
    char pad004[8];                 /* +0x004 */
    RGB pal[256];                   /* +0x00c 768-byte VGA palette */
    char pad30c[0x614 - 0x30c];     /* +0x30c */
    unsigned char *wal_buf;         /* +0x614 .WAL pixel buffer */
    int wal_w;                      /* +0x618 .WAL width */
    int wal_h;                      /* +0x61c .WAL height */
};

int t_47b0(G64 *p, RGB *target)
{
    RGB unused_pal[256];
    int i, same, matched = 0;

    (void)unused_pal;
    outportb(0x3c8, 0);
    for (i = 0; i <= 255; i++) {
        same = 0;
        if (target[i].r == p->pal[i].r)
            same++;
        else if (p->pal[i].r < target[i].r)
            p->pal[i].r++;
        else
            p->pal[i].r--;

        if (target[i].g == p->pal[i].g)
            same++;
        else if (p->pal[i].g < target[i].g)
            p->pal[i].g++;
        else
            p->pal[i].g--;

        if (target[i].b == p->pal[i].b)
            same++;
        else if (p->pal[i].b < target[i].b)
            p->pal[i].b++;
        else
            p->pal[i].b--;

        if (same == 3)
            matched++;

        outportb(0x3c9, p->pal[i].r >> 2);
        outportb(0x3c9, p->pal[i].g >> 2);
        outportb(0x3c9, p->pal[i].b >> 2);
    }
    if (matched != 256)
        return 1;
    else
        return 0;
}

int t_4970(G64 *p, char *name)
{
    char fname[48];
    unsigned short w, h;

    g_67bfc(fname, "%s.WAL", name);
    if (g_21e0(p->fh, fname, &w, &h) != 1)
        return 0;
    p->wal_w = w;
    p->wal_h = h;
    p->wal_buf = (unsigned char *)g_667b0(p->wal_w * p->wal_h);
    if (!p->wal_buf)
        return 0;
    if (g_1f60(p->fh, fname, p->wal_buf, 4, p->wal_w * p->wal_h) != 1) {
        g_6679c(p->wal_buf);
        return 0;
    }
    return 1;
}

__asm__(".align 4");

}
