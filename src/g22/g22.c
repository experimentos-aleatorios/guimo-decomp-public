/* g22.c -- RECOVERED C for the tile-collision probe pair 0x31808/0x32c18.
 *
 * Round m52_31808c (from the m51_31808 research): the body is
 * probes/m51_31808/FINAL31808.c, which compiles byte-identically to the
 * target row under the pinned GCC 2.7.2.1 (host cc1 + native gas, official
 * DOS cc1 + native gas, official DOS cc1 + DOS as; see that probe's
 * RESEARCH.md).
 *
 * ALIGNMENT LAW (measured this round): the pinned cc1's jump/loop alignment
 * is emitted at SECTION offsets, so a C function's own bytes depend on its
 * object offset.  The same body compiled at offset 1 is 777 B and differs at
 * +0x3c; at offset 16 it is the target's 778 B, diff 0.  Both target slices
 * therefore sit at object offsets that are 16-byte aligned.  g22_pad0 (ret +
 * 15 nops) and g22_pad1 (ret + 15 nops) are ALIGNMENT ANCHORS, not target
 * bytes: they put t_31808 at 0x10 and t_32c18 at 0x330 (both mod 16 == 0).
 * g22_padend terminates the twin's slice at its 9-B fill.  coffsplit slices
 * per function, so the anchors' slices are not named by the layout and their
 * bytes never reach the image.
 *
 * The two file-scope `__asm__` blocks are the target's own 6-B INTER-FUNCTION
 * FILL (0x8d 0xb6 00 00 00 00) after each body; they are target bytes, not
 * code.  The second target row's census fill is 9 B, but its last 3 B are the
 * head of the next function (G23 at 0x32f28) and the G23 slice supplies them;
 * the G22 twin's own slice is 784 B (778 code + 6 fill), exactly its slot.
 */
typedef unsigned char u8;
typedef unsigned short u16;

static __inline__ int cellcheck(char *p, u16 cx, u16 cy)
{
    char *b = *(char **)(p + 8);
    int idx;
    u8 f;
    int e;
    int cx0, cy0;

    idx = *(u16 *)(*(int *)(b + 0x624) +
                   ((cx >> 4) * 2) + ((cy >> 4) * *(u16 *)(b + 0x628) * 2));
    f = *(u8 *)(b + 0x3550 + idx);
    if (f & 1) {
        e = *(int *)(b + 0x634 + 4 * *(u8 *)(b + 0x670 + idx));
        cx0 = cx & 0xf;
        cy0 = (cy & 0xf) * 16;
        e += *(int *)(b + 0xfd0 + idx * 4);
        e += cx0;
        if (*(u8 *)(e + cy0) != 0)
            goto r1;
        if (f & 0x40)
            goto r1;
        goto r0;
    }
    goto r0;
r1:
    return 1;
r0:
    return 0;
}

void g22_pad0(void)
{
}

__asm__(".byte 0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90");

int t_31808(char *p)
{
    u16 cx;
    short cy;
    unsigned x, y, dc, tx, ty;
    unsigned qb;
    register int r __asm__("eax");
    char *a;
    int row, map, c, d, row4, base;
    u16 sv;

    tx = *(unsigned int *)(p + 0x40) >> 7;
    qb = (u16)(*(u8 *)(*(int *)(p + 0x60) + 0x3fc) >> 1);
    ty = *(unsigned int *)(p + 0x44) >> 7;
    cx = (u16)tx + qb;
    cy = (short)ty + (short)-78;
    if (*(int *)(p + 0xd4) != 1)
        goto C;
    x = cx;
    if (x << 7 < *(unsigned int *)(p + 0xd8) ||
        x << 7 > *(unsigned int *)(p + 0xe0))
        goto C;
    y = (u16)cy;
    if (y << 7 < (dc = *(unsigned int *)(p + 0xdc)) ||
        y << 7 > *(unsigned int *)(p + 0xe4))
        goto C;
    a = *(char **)(p + 0xe8);
    base = *(int *)(a + 0x60);
    row = *(int *)(a + 0x68);
    map = ((int *)base)[row];
    c = *(unsigned int *)(p + 0xd8) >> 7;
    row4 = row * 4;
    c -= *(u8 *)(base + row4 + 0x1f5);
    d = (dc >> 7) - *(u8 *)(base + row4 + 0x1f6);
    if (*(u8 *)((x - c) + map + (y - d) * *(u16 *)map + 4) == 0) {
        r = cellcheck(p, cx, cy);
        goto test;
    }
    r = cellcheck(p, cx, cy);
    if ((short)r) r = 1;
    r = 1;
    goto hit;
C:
    r = cellcheck(p, cx, cy);
test:
    if ((short)r)
        goto hit;
miss:
    sv = *(u16 *)(p + 0x52);
    *(int *)(p + 0x44) -= sv;
    return sv;
hit:
    *(int *)(p + 0xa4) = 4;
    *(int *)(p + 0x1c4) = 0xa;
    *(int *)(p + 0x1c8) = 1;
    return r;
}

__asm__(".byte 0x8d,0xb6,0x00,0x00,0x00,0x00");

void g22_pad1(void)
{
}

__asm__(".byte 0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90");

int t_32c18(char *p)
{
    u16 cx;
    short cy;
    unsigned x, y, dc, tx, ty;
    unsigned qb;
    register int r __asm__("eax");
    char *a;
    int row, map, c, d, row4, base;
    u16 sv;

    tx = *(unsigned int *)(p + 0x40) >> 7;
    qb = (u16)(*(u8 *)(*(int *)(p + 0x60) + 0x3fc) >> 1);
    ty = *(unsigned int *)(p + 0x44) >> 7;
    cx = (u16)tx + qb;
    cy = (short)ty + (short)-78;
    if (*(int *)(p + 0xd4) != 1)
        goto C;
    x = cx;
    if (x << 7 < *(unsigned int *)(p + 0xd8) ||
        x << 7 > *(unsigned int *)(p + 0xe0))
        goto C;
    y = (u16)cy;
    if (y << 7 < (dc = *(unsigned int *)(p + 0xdc)) ||
        y << 7 > *(unsigned int *)(p + 0xe4))
        goto C;
    a = *(char **)(p + 0xe8);
    base = *(int *)(a + 0x60);
    row = *(int *)(a + 0x68);
    map = ((int *)base)[row];
    c = *(unsigned int *)(p + 0xd8) >> 7;
    row4 = row * 4;
    c -= *(u8 *)(base + row4 + 0x1f5);
    d = (dc >> 7) - *(u8 *)(base + row4 + 0x1f6);
    if (*(u8 *)((x - c) + map + (y - d) * *(u16 *)map + 4) == 0) {
        r = cellcheck(p, cx, cy);
        goto test;
    }
    r = cellcheck(p, cx, cy);
    if ((short)r) r = 1;
    r = 1;
    goto hit;
C:
    r = cellcheck(p, cx, cy);
test:
    if ((short)r)
        goto hit;
miss:
    sv = *(u16 *)(p + 0x52);
    *(int *)(p + 0x44) -= sv;
    return sv;
hit:
    *(int *)(p + 0xa4) = 4;
    *(int *)(p + 0x1c4) = 0xa;
    *(int *)(p + 0x1c8) = 1;
    return r;
}

__asm__(".byte 0x8d,0xb6,0x00,0x00,0x00,0x00");

void g22_padend(void)
{
}
