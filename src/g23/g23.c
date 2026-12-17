/* g23.c -- RECOVERED C for the tile-collision probe 0x31b18 / twin 0x32f28.
 *
 * Round m54_31b18 (from the m53_31b18 corrected semantics + the m51
 * allocator method): the body is probes/m54_31b18/M54.c.  It compiles to the
 * target's 778 B at object offset 16 under the pinned GCC 2.7.2.1 (host cc1 +
 * native gas measured this round; the official DOS chain is graded by the
 * whole-image build).
 *
 * ALIGNMENT LAW (m52): the pinned cc1's jump/loop alignment is emitted at
 * SECTION offsets, so a C function's bytes depend on its object offset.  The
 * two bodies therefore sit at offsets 0x10 and 0x330 (both mod 16 == 0)
 * behind the g23_pad0 / g23_pad1 anchors (ret + 15 nops), exactly as the g22
 * pair does.  coffsplit slices per function, so the anchors' slices are not
 * named by the layout and their bytes never reach the image.
 *
 * ALLOCATOR LAW (m54): the target's prologue keeps tx in %esi, q in %edx,
 * qb in %cx (via movzbw), ty in %edi (spilled to 0x14), cy in %bp.  The
 * source that reproduces it names qb/qd as u16 and truncates ty through an
 * explicit `unsigned t`: `t = (u16)ty; cy = t + qd;` (the 16-bit temp makes
 * the target's `mov 0x14(%esp),%bp; add %ax,%bp`).  cx is
 * `qb + (u16)tx` (the target's `movzbw %al,%cx; add %si,%cx`).  The miss
 * path returns `sv = p->0x52` (the m51/m53 miss law), and the hit path stores
 * 3/0xa/1.  The cell check is the m51 int-return body with u16 params, three
 * inlined copies, and no `out` parameter (the 0x20/0x1c/0x18 stores are the
 * inlined `u8 f` spill slots).
 *
 * The two file-scope `__asm__` blocks are the target's own 6-B INTER-FUNCTION
 * FILL (0x8d 0xb6 00 00 00 00) after each body; they are target bytes, not
 * code.  g23_padend terminates the twin's slice.
 */
typedef unsigned char u8;
typedef unsigned short u16;

static __inline__ int cellcheck(char *p, u16 cx, u16 cy )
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

void g23_pad0(void)
{
}
__asm__(".byte 0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90");

int t_31b18(char *p)
{
    u16 cx;
    short cy;
    unsigned x, y, dc, tx, ty;
    u16 qb;
    u16 qd;
    unsigned t;
    register int r __asm__("eax");
    char *a;
    int row, map, c, d, row4, base;
    u16 sv;

    tx = *(unsigned int *)(p + 0x40) >> 7;
    qb = (u16)(*(u8 *)(*(int *)(p + 0x60) + 0x3fc) >> 1);
    ty = *(unsigned int *)(p + 0x44) >> 7;
    qd = *(u8 *)(*(int *)(p + 0x60) + 0x3fd);
    cx = qb + (u16)tx;
    t = (u16)ty;
    cy = t + qd;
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
        r = cellcheck(p, cx, cy );
        goto test;
    }
    r = cellcheck(p, cx, cy );
    if ((short)r) r = 1;
    r = 1;
    goto hit;
C:
    r = cellcheck(p, cx, cy );
test:
    if ((short)r)
        goto hit;
miss:
    sv = *(u16 *)(p + 0x52);
    *(int *)(p + 0x44) += sv;
    return sv;
hit:
    *(int *)(p + 0xa4) = 3;
    *(int *)(p + 0x1c4) = 0xa;
    *(int *)(p + 0x1c8) = 1;
    return r;
}
__asm__(".byte 0x8d,0xb6,0x00,0x00,0x00,0x00");

void g23_pad1(void)
{
}
__asm__(".byte 0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90,0x90");

int t_32f28(char *p)
{
    u16 cx;
    short cy;
    unsigned x, y, dc, tx, ty;
    u16 qb;
    u16 qd;
    unsigned t;
    register int r __asm__("eax");
    char *a;
    int row, map, c, d, row4, base;
    u16 sv;

    tx = *(unsigned int *)(p + 0x40) >> 7;
    qb = (u16)(*(u8 *)(*(int *)(p + 0x60) + 0x3fc) >> 1);
    ty = *(unsigned int *)(p + 0x44) >> 7;
    qd = *(u8 *)(*(int *)(p + 0x60) + 0x3fd);
    cx = qb + (u16)tx;
    t = (u16)ty;
    cy = t + qd;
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
        r = cellcheck(p, cx, cy );
        goto test;
    }
    r = cellcheck(p, cx, cy );
    if ((short)r) r = 1;
    r = 1;
    goto hit;
C:
    r = cellcheck(p, cx, cy );
test:
    if ((short)r)
        goto hit;
miss:
    sv = *(u16 *)(p + 0x52);
    *(int *)(p + 0x44) += sv;
    return sv;
hit:
    *(int *)(p + 0xa4) = 3;
    *(int *)(p + 0x1c4) = 0xa;
    *(int *)(p + 0x1c8) = 1;
    return r;
}
__asm__(".byte 0x8d,0xb6,0x00,0x00,0x00,0x00");

void g23_padend(void)
{
}
