/* g7.c -- round s40_inits: the MONSTER BAND's header inits, 24 rows, 2,816 B.
 *
 * The band 0x22cb8..0x4108c is ONE family: every member starts with a header
 * initialiser of the same shape -- one argument, a run of constant stores into
 * the LV4 struct (+0x24 type id, +0x20 class, +0x30/+0x34..+0x3e preset block,
 * +0x9c/+0xa0/+0xa4 game block, then a per-row tail), then `ret`.
 *
 * MEASURED LAW (this round): 24 of the band's census rows are OVER-MERGED --
 * each row's byte span is the header init PLUS the next function (the AI/update
 * body), so the row's real first function ends at its own `ret`.  The init sizes
 * here are those `ret`-derived lengths (94..144 B), transcribed by
 * probes/s40_inits/gen_init.py from the target's own store stream, which is why
 * every store is in the target's order and with the target's width.
 *
 * Field offsets are used through SI/SW/SB rather than struct members: the band
 * writes offsets (+0x15c, +0x1c8, +0x2a8, +0x2b4) that the LV4 layout in
 * src/g4/g4.c does not name, and the macros make the width explicit.
 */
typedef struct LV4 LV4;
struct LV4 { char p[0xa18]; };
#define SI(s,o,v) (*(int *)((char *)(s) + (o)) = (v))
#define SW(s,o,v) (*(unsigned short *)((char *)(s) + (o)) = (v))
#define SB(s,o,v) (*(unsigned char *)((char *)(s) + (o)) = (v))

/* ANCHOR, not a placed row: coffsplit's pool slice eats whatever sits at object
 * offset 0 (the s33/s38 device).  Claims no target byte. */
void g7_pad0(void)
{
}

/* target row 0x22cb8: 144 B of constant stores, then `ret` (census row 454 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_22cb8(void *s)
{
    SI(s,0x24,0x2f);
    SI(s,0x20,0x3);
    SI(s,0x15c,0x32);
    SI(s,0x1c4,0x5);
    SI(s,0x1c8,0x3);
    SI(s,0x30,0x64);
    SW(s,0x34,0x14);
    SW(s,0x36,0x6400);
    SW(s,0x38,0x3);
    SW(s,0x3a,0xc0);
    SW(s,0x3c,0x280);
    SB(s,0x3e,0x10);
    SI(s,0x6c,0x0);
    SI(s,0x78,0x1);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x1);
    SI(s,0x2a8,0x1);
    SI(s,0x16c,0xfffffff4);
}

/* target row 0x2b110: 144 B of constant stores, then `ret` (census row 657 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_2b110(void *s)
{
    SI(s,0x24,0x11);
    SI(s,0x20,0x5);
    SI(s,0x15c,0x21);
    SI(s,0x1c4,0x3);
    SI(s,0x1c8,0x5);
    SI(s,0x30,0x28);
    SW(s,0x34,0x1e);
    SW(s,0x36,0x6400);
    SW(s,0x38,0x3);
    SW(s,0x3a,0xc0);
    SW(s,0x3c,0x280);
    SB(s,0x3e,0x10);
    SI(s,0x6c,0x0);
    SI(s,0x78,0x1);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x2b4,0x1);
}

/* target row 0x2b624: 104 B of constant stores, then `ret` (census row 1132 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_2b624(void *s)
{
    SI(s,0x24,0x2c);
    SI(s,0x20,0x4);
    SI(s,0x30,-1);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x40);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x10);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x1c0,0x0);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_2b624_end\n_g7_2b624_end:");

/* target row 0x2cc04: 124 B of constant stores, then `ret` (census row 771 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_2cc04(void *s)
{
    SI(s,0x24,0x4d);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x9);
    SI(s,0x30,-1);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x0);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x1);
    SI(s,0x168,0x1);
    SI(s,0x1c4,0x0);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_2cc04_end\n_g7_2cc04_end:");

/* target row 0x2e6f8: 94 B of constant stores, then `ret` (census row 435 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_2e6f8(void *s)
{
    SI(s,0x24,0x1);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x6);
    SI(s,0x30,-1);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_2e6f8_end\n_g7_2e6f8_end:");

/* target row 0x2ff88: 114 B of constant stores, then `ret` (census row 627 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_2ff88(void *s)
{
    SI(s,0x24,0x16);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,0x64);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x168,0x1);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_2ff88_end\n_g7_2ff88_end:");

/* target row 0x30d58: 104 B of constant stores, then `ret` (census row 307 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_30d58(void *s)
{
    SI(s,0x24,0x1b);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,-1);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_30d58_end\n_g7_30d58_end:");

/* target row 0x30eb8: 104 B of constant stores, then `ret` (census row 327 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_30eb8(void *s)
{
    SI(s,0x24,0x1c);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,-1);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_30eb8_end\n_g7_30eb8_end:");

/* target row 0x32158: 114 B of constant stores, then `ret` (census row 642 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_32158(void *s)
{
    SI(s,0x24,0x27);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,0x64);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x168,0x1);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_32158_end\n_g7_32158_end:");

/* target row 0x32408: 104 B of constant stores, then `ret` (census row 327 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_32408(void *s)
{
    SI(s,0x24,0x28);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,-1);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_32408_end\n_g7_32408_end:");

/* target row 0x32578: 114 B of constant stores, then `ret` (census row 455 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_32578(void *s)
{
    SI(s,0x24,0x29);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x1);
    SI(s,0x30,-1);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x1);
    SI(s,0x1c4,0x0);
    SI(s,0xfc,0x1);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_32578_end\n_g7_32578_end:");

/* target row 0x33db8: 104 B of constant stores, then `ret` (census row 327 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_33db8(void *s)
{
    SI(s,0x24,0x36);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,-1);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_33db8_end\n_g7_33db8_end:");

/* target row 0x34088: 114 B of constant stores, then `ret` (census row 627 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_34088(void *s)
{
    SI(s,0x24,0x3a);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,0x64);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x168,0x1);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_34088_end\n_g7_34088_end:");

/* target row 0x34c68: 114 B of constant stores, then `ret` (census row 642 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_34c68(void *s)
{
    SI(s,0x24,0x46);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,0x64);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x168,0x1);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_34c68_end\n_g7_34c68_end:");

/* target row 0x35588: 124 B of constant stores, then `ret` (census row 626 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_35588(void *s)
{
    SI(s,0x24,0x4e);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,0x64);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x168,0x1);
    SI(s,0x164,0x1);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_35588_end\n_g7_35588_end:");

/* target row 0x36098: 114 B of constant stores, then `ret` (census row 610 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_36098(void *s)
{
    SI(s,0x24,0x54);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,0x64);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x168,0x1);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_36098_end\n_g7_36098_end:");

/* target row 0x36328: 114 B of constant stores, then `ret` (census row 626 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_36328(void *s)
{
    SI(s,0x24,0x57);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,0x64);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x168,0x1);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_36328_end\n_g7_36328_end:");

/* target row 0x365c8: 114 B of constant stores, then `ret` (census row 642 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_365c8(void *s)
{
    SI(s,0x24,0x59);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,0x64);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x168,0x1);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_365c8_end\n_g7_365c8_end:");

/* target row 0x394ac: 114 B of constant stores, then `ret` (census row 1453 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_394ac(void *s)
{
    SI(s,0x24,0x15);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x2);
    SI(s,0x30,0x5);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x4);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x5);
    SI(s,0xec,0x0);
    SI(s,0x1c8,0x0);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_394ac_end\n_g7_394ac_end:");

/* target row 0x3a50c: 104 B of constant stores, then `ret` (census row 1997 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_3a50c(void *s)
{
    SI(s,0x24,0x21);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x2);
    SI(s,0x30,0xf);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x100);
    SW(s,0x3c,0x200);
    SB(s,0x3e,0x10);
    SI(s,0xec,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x3);
}

/* s87_window: zero-byte end label.  coffsplit cuts a slice at a LABEL, so
 * without this the NEXT function's `.align 4` pad is cut into this
 * function's slice and overwrites the adjacent string's head.  Emits
 * no byte (a symbol definition, not an instruction). */
__asm__(".globl _g7_3a50c_end\n_g7_3a50c_end:");

/* target row 0x4108c: 134 B of constant stores, then `ret` (census row 4162 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_4108c(void *s)
{
    SI(s,0x24,0x65);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x2);
    SI(s,0x30,0x4b);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x3);
    SW(s,0x3a,0x100);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x10);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0xec,0x0);
    SI(s,0x1c4,0xb4);
    SI(s,0x1c8,0x0);
    SI(s,0x1cc,0x3);
}

/* target row 0x36d78: 114 B of constant stores, then `ret` (census row 4721 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_36d78(void *s)
{
    SI(s,0x24,0x51);
    SI(s,0x1c0,0x1);
    SI(s,0x20,0x7);
    SI(s,0x30,-1);
    SW(s,0x36,0x3200);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x200);
    SW(s,0x3c,0x100);
    SB(s,0x3e,0x0);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x1);
    SI(s,0x164,0x1);
    SI(s,0x168,0x1);
}

/* target row 0x26cb8: 144 B of constant stores, then `ret` (census row 2861 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_26cb8(void *s)
{
    SI(s,0x24,0x64);
    SI(s,0x20,0x3);
    SI(s,0x15c,0x15);
    SI(s,0x1c4,0x5);
    SI(s,0x1c8,0x3);
    SI(s,0x30,0x14);
    SW(s,0x34,0xf);
    SW(s,0x36,0x6400);
    SW(s,0x38,0x3);
    SW(s,0x3a,0xc8);
    SW(s,0x3c,0x280);
    SB(s,0x3e,0x10);
    SI(s,0x6c,0x0);
    SI(s,0x78,0x1);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x2a8,0x0);
}

/* target row 0x27c38: 144 B of constant stores, then `ret` (census row 4125 B is
 * OVER-MERGED: the bytes after this `ret` are the next function). */
void g7_27c38(void *s)
{
    SI(s,0x24,0x68);
    SI(s,0x20,0x3);
    SI(s,0x15c,0x33);
    SI(s,0x1c4,0x5);
    SI(s,0x1c8,0x3);
    SI(s,0x30,0x29a);
    SW(s,0x34,0x1e);
    SW(s,0x36,0x6400);
    SW(s,0x38,0x1);
    SW(s,0x3a,0x100);
    SW(s,0x3c,0x280);
    SB(s,0x3e,0x10);
    SI(s,0x6c,0x0);
    SI(s,0x78,0x1);
    SI(s,0x9c,0x3);
    SI(s,0xa0,0x1);
    SI(s,0xa4,0x4);
    SI(s,0x2a8,0x1);
}



