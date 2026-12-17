/* g2b.c -- the PALETTE band's BIOS-interrupt rows, reconstructed from the
 * target's own bytes: game/guimo.exe .text band 0x34c0..0x3d60
 * (round s28_palband, series S).
 *
 * WHAT THESE ROWS ARE, measured from the target (not assumed): every one of them
 * builds two `union REGS` (0x24 B each -- that is exactly the `sub $0x48,%esp`
 * in their prologues), writes fields at the union's own measured offsets, and
 * calls 0x67858 = libc `int86.o::_int86` (meta/CENSUS_symbols_derived.tsv).  The
 * offsets decode against the PINNED header, not against memory:
 *   tools' include/dos.h  struct DWORDREGS { edi,esi,ebp,cflag,ebx,edx,ecx,eax,
 *                                              eflags }  -> ebx 0x10, eax 0x1c
 *                         struct BYTEREGS  { ... cflag 0x0c, bl 0x10, bh 0x11,
 *                                              dl 0x14, dh 0x15, cl 0x18, ch 0x19,
 *                                              al 0x1c, ah 0x1d ... }
 * so `movl $0x13,-0x8(%ebp)` with the in-block at -0x24 is in.d.eax = 0x13 (int
 * 0x10, AX = 0x0013 = set mode 13h), and `movb $0x10,-0x7 / $0x15,-0x8` is
 * in.h.ah = 0x10 / in.h.al = 0x15 (AX = 0x1015 = read a block of DAC registers).
 *
 * THE FLAG FAMILY IS THIS TUs OWN (measured, not inherited): every row opens
 * `push ebp; mov ebp,esp`, so the TU is built WITHOUT -fomit-frame-pointer (that
 * is src/fio and src/fio2's set, not this band's -- see src/g2/g2.c's header),
 * with -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4.
 *
 * Row -> census row map (sizes are the FUNCTION extents, measured from the
 * target's own next-function start):
 *   0x37b0   32 B   set video mode 13h
 *   0x3930   32 B   set video mode 3   (the census row at 0x3930 is 109 B: it
 *                                       also carries 0x3950, a second function)
 *   0x3950   77 B   read the DAC block of the colour at index `idx`
 *   0x39a0  112 B   set one palette entry: the DAC call + the in-object store
 */

#include <dos.h>

/* A one-byte anchor so the FIRST real function does not sit at object offset 0:
 * coffsplit's planner treats offset 0 as a head pad (a C symbol whose value is 0
 * is indistinguishable from "no value"), and without the anchor the 0x37b0 row is
 * swallowed by the literal-pool slice -- MEASURED in this round's first build
 * ("place: G2B_0000.O is 48 B but its slot to 0x37d0 is 32 B").  Same device, same
 * reason, as src/g2/g2.c's g2_pad0.  NOT placed; claims no target byte. */
void g2b_pad0(void)
{
}

/* 0x37b0 (32 B, 1 caller).  The whole row is the two unions plus one store and
 * one call: the prologue's `sub $0x48,%esp` IS `sizeof(union REGS) * 2`. */
void g2b_37b0(void)
{
    union REGS in, out;

    in.d.eax = 0x13;
    int86(0x10, &in, &out);
}

/* 0x3930 (32 B, 1 caller): the same row with AX = 0x0003 (text mode 80x25). */
void g2b_3930(void)
{
    union REGS in, out;

    in.d.eax = 0x3;
    int86(0x10, &in, &out);
}

/* 0x3950 (77 B, 1 caller).  int 0x10 AX = 0x1015 (read DAC registers):
 *   in.d.ebx = idx        (the target zero-extends a BYTE argument: `mov 0xc
 *                          (%ebp),%al; and $0xff,%eax; mov %eax,-0x14(%ebp)`)
 *   in.h.ah = 0x10, in.h.al = 0x15
 * and the three components are read back out of `out`'s BYTEREGS halves -- the
 * target's own offsets, 0x15/0x19/0x18 from the out-block's base, are dh/ch/cl.
 * The first argument slot (0x8(%ebp)) is NEVER read: the same leading slot the
 * s7_fio2 rows measured, so it is declared and unused (`void *ctx`). */
void g2b_3950(void *ctx, unsigned char idx, unsigned char *a, unsigned char *b,
              unsigned char *c)
{
    union REGS in, out;

    (void)ctx;
    in.h.ah = 0x10;
    in.h.al = 0x15;
    in.d.ebx = idx;
    int86(0x10, &in, &out);
    *a = out.h.dh;
    *b = out.h.ch;
    *c = out.h.cl;
}

/* 0x39a0 (112 B, 1 caller).  int 0x10 AX = 0x1010 (set a block of DAC
 * registers) for ONE entry, then the same three bytes are written into the
 * object at +0xc, the palette array's own offset (3 bytes per entry).
 *
 * The three colour arguments are spilled to the frame BEFORE the call (the
 * target copies 0xc(%ebp)/0x10/0x14/0x18 into -0x4c/-0x50/-0x54 and reads them
 * back from there twice: once into in.h.dh/ch/cl, once into the object), and
 * `idx * 3` is computed AFTER the call because only the object stores use it. */
typedef struct G2BRGB { unsigned char r, g, b; } G2BRGB;
typedef struct G2B { char pad[0xc]; G2BRGB pal[0x100]; } G2B;

/* MEASURED, 9 source shapes: the palette must be a 3-byte-element array at
 * +0xc (`s->pal[idx].r/g/b`).  `s->raw[0xc + idx*3]` on a char buffer, a
 * `char *p = s->raw + 0xc` window and a cast form ALL make gcc emit
 * `add %esi,%ebx; mov %dl,0xc(%ebx)` -- one instruction longer and 25 bytes of
 * the row wrong -- while the plot below emits the target's own
 * `mov %dl,0xc(%ebx,%esi,1)` (SIB base=3*idx, index=`s`).  4 unmasked bytes
 * remain and they are the CALL DISPLACEMENT (a relocation), so the row is
 * byte-identical once the link resolves `_int86` at 0x67858. */
void g2b_39a0(G2B *s, unsigned char idx, unsigned char r, unsigned char g,
              unsigned char b)
{
    union REGS in, out;

    in.h.ah = 0x10;
    in.h.al = 0x10;
    in.d.ebx = idx;
    in.h.dh = r;
    in.h.ch = g;
    in.h.cl = b;
    int86(0x10, &in, &out);
    s->pal[idx].r = r;
    s->pal[idx].g = g;
    s->pal[idx].b = b;
}
