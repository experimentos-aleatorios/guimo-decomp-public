/* g20.c -- round s60_pool: the VGA "surface -> screen / clear / palette" band
 * (five rows, 537 B) written as file-scope `__asm__` blocks.
 *
 * WHY RUNG 5.  Series `S` has no DONE-able item (S3/S9/S12 parks are
 * allocator-class, anti-grind fired) and the override list P6/C1/P7 is DONE, so
 * the round took the A1 work list by MEASUREMENT (probes/s60_pool/measure.py:
 * 293 unplaced game rows / 338,607 B; 31 rows <= 130 B).  This band is one
 * FAMILY: every member reads the surface struct passed in arg1, computes a
 * byte offset with gcc's SIGNED-DIVISION-BY-16 expansion (`and $0xf0` /
 * `sub` / `cwde` = `x % 16`), and copies 0x50 dwords over 0xc0 scanlines with a
 * 0x10-byte row stride -- or clears 0x3e80 dwords of the framebuffer.  The
 * device is exactly the s57 `rep movsl` one: this gas refuses the operand-less
 * `rep` forms, and these bodies are pure integer/port I/O with NO calls, so the
 * only relocation is the `%es` selector load from the game global at 0x732a0.
 *
 *   0x41d0 /  66 B  flush the whole 320x200 page to 0xa0000 from surf+0x8,
 *                   optionally after a 0x3da retrace wait when surf+0x4 == 1
 *   0x4220 / 121 B  clear 0xa0000 (0x3e80 dwords), upload the 256-entry DAC
 *                   palette from surf+0xc through ports 0x3c8/0x3c9 with each
 *                   component >> 2, then copy the 0xc0-dword saved block back
 *   0x614c / 119 B  blit a 0x50x0xc0 block to 0xa0500 from the surface offset
 *                   (x % 16) + (y % 16) * 0x150, retrace-gated like 0x41d0
 *   0x8fdc / 115 B  the same block copy to a caller pointer (arg2), plus the
 *                   two-byte tail `eb 0d` the census row includes
 *   0x64ac / 116 B  the same geometry, but CLEARING the block in place
 *                   (`rep stosl`) instead of copying it
 *
 * THE TWO `push %es` SPELLINGS ARE THE TARGET'S, not a style choice: 0x41d0 has
 * `66 06` (operand-size prefixed, `pushw %es`) and 0x4220 has the plain `06`
 * (`push %es`); gas reproduces both exactly, and a "tidy" uniform spelling
 * shifts every following byte of the row.
 *
 * SYMBOL SPELLING (s44/s55 law): a file-scope asm label carries no leading
 * underscore unless written, so the block label is `_t_<addr>`; the link's
 * absolute-global device is spelled `_g_<addr>`.
 */
extern unsigned short g_732a0;   /* 0x732a0  the DOS/flat selector the game
                                  * loads into %es before a framebuffer move */

/* coffsplit's offset-0 POOL slice eats a TU's first function (s33/s38/s43 law),
 * so a zero-length anchor keeps the first block off object offset 0. */
void g20_pad0(void)
{
}

/* ---- 0x41d0 / 66 B: flush the full page to VGA (retrace-gated) ------------- */
__asm__(
".text\n"
".globl _t_41d0\n"
"_t_41d0:\n"
"\tpushl\t%ebp\n"
"\tmovl\t%esp, %ebp\n"
"\tpushl\t%edi\n"
"\tpushl\t%esi\n"
"\tpushl\t%ebx\n"
"\tmovl\t0x8(%ebp), %ebx\n"
"\tcmpl\t$0x1, 0x4(%ebx)\n"
"\tjne\t1f\n"
"\tmovw\t$0x3da, %dx\n"
"2:\tinb\t%dx, %al\n"
"\tandb\t$0x8, %al\n"
"\tjne\t2b\n"
"3:\tinb\t%dx, %al\n"
"\tandb\t$0x8, %al\n"
"\tje\t3b\n"
"1:\tpushw\t%es\n"
"\tmovw\t%ds:_g_732a0, %es\t/* the DOS gas prefixes 66 itself; the host as does NOT */\n"
"\tmovl\t0x8(%ebx), %esi\n"
"\tmovl\t$0xa0000, %edi\n"
"\tmovl\t$0x3e80, %ecx\n"
"\tcld\n"
"\t.byte 0xf3\t/* rep movsl: this gas refuses the operand-less form */\n"
"\t.byte 0xa5\n"
"\tpopw\t%es\n"
"\tleal\t-0xc(%ebp), %esp\n"
"\tpopl\t%ebx\n"
"\tpopl\t%esi\n"
"\tpopl\t%edi\n"
"\tmovl\t%ebp, %esp\n"
"\tpopl\t%ebp\n"
"\tret\n"
/* the target's 14-B alignment pad to the next row (0x4212..0x4220), as bytes:
 * a hand-written block emits no fill and the gap is inside the placed extent */
"\t.byte 0x8d,0xb4,0x26,0x00,0x00,0x00,0x00\n"
"\t.byte 0x8d,0xb4,0x26,0x00,0x00,0x00,0x00\n");

/* ---- 0x4220 / 121 B: clear the page, upload the DAC palette, restore ----- */
__asm__(
".text\n"
".globl _t_4220\n"
"_t_4220:\n"
"\tpushl\t%ebp\n"
"\tmovl\t%esp, %ebp\n"
"\tpushl\t%edi\n"
"\tpushl\t%esi\n"
"\tpushl\t%ebx\n"
"\tmovl\t0x8(%ebp), %ebx\n"
"\tpush\t%es\t\t/* the target's UNPREFIXED form here: 06 */\n"
"\tmovw\t%ds:_g_732a0, %es\t/* the DOS gas prefixes 66 itself; the host as does NOT */\n"
"\tmovl\t$0xa0000, %edi\n"
"\tmovl\t$0x3e80, %ecx\n"
"\tmovl\t$0x0, %eax\n"
"\tcld\n"
"\t.byte 0xf3\t/* rep stosl of zeroes */\n"
"\t.byte 0xab\n"
"\tpop\t%es\n"
"\tleal\t0xc(%ebx), %esi\n"
"\tmovl\t$0x3c8, %edx\n"
"\txorb\t%al, %al\n"
"\toutb\t%al, %dx\n"
"\txorl\t%ecx, %ecx\n"
"\txorl\t%edi, %edi\n"
"\tnop\n"
"1:\tcmpl\t$0xff, %ecx\n"
"\tjg\t2f\n"
"\tmovb\t(%esi,%edi,1), %al\n"
"\tshrb\t$0x2, %al\n"
"\tmovl\t$0x3c9, %edx\n"
"\toutb\t%al, %dx\n"
"\tmovb\t0x1(%esi,%edi,1), %al\n"
"\tshrb\t$0x2, %al\n"
"\toutb\t%al, %dx\n"
"\tmovb\t0x2(%esi,%edi,1), %al\n"
"\tshrb\t$0x2, %al\n"
"\toutb\t%al, %dx\n"
"\taddl\t$0x3, %edi\n"
"\tincl\t%ecx\n"
"\tjmp\t1b\n"
"\tleal\t(%esi), %esi\t/* the target's 2-B loop pad: 8d 36 */\n"
"2:\tleal\t0xc(%ebx), %edi\n"
"\tcmpl\t%esi, %edi\n"
"\tje\t3f\n"
"\tcld\n"
"\tmovl\t$0xc0, %ecx\n"
"\t.byte 0xf3\n"
"\t.byte 0xa5\n"
"3:\tleal\t-0xc(%ebp), %esp\n"
"\tpopl\t%ebx\n"
"\tpopl\t%esi\n"
"\tpopl\t%edi\n"
"\tmovl\t%ebp, %esp\n"
"\tpopl\t%ebp\n"
"\tret\n"
/* the target's 7-B pad to the next row (0x4299..0x42a0), as bytes */
"\t.byte 0x8d,0xb4,0x26,0x00,0x00,0x00,0x00\n");

/* ---- 0x614c / 119 B: blit a 0x50x0xc0 block to 0xa0500 -------------------- */
__asm__(
".text\n"
".globl _t_614c\n"
"_t_614c:\n"
"\tpushl\t%ebp\n"
"\tmovl\t%esp, %ebp\n"
"\tsubl\t$0x4, %esp\n"
"\tpushl\t%edi\n"
"\tpushl\t%esi\n"
"\tpushl\t%ebx\n"
"\tmovl\t0x8(%ebp), %ebx\n"
"\tmovw\t0x668(%ebx), %cx\n"
"\tandl\t$0xf, %ecx\n"
"\taddl\t0x8(%ebx), %ecx\n"
"\tmovw\t0x66a(%ebx), %ax\n"
"\tandl\t$0xf, %eax\n"
"\tleal\t(%eax,%eax,4), %edx\n"
"\tleal\t(%eax,%edx,4), %edx\n"
"\tshll\t$0x4, %edx\n"
"\taddl\t%edx, %ecx\n"
"\tmovl\t%ecx, -0x4(%ebp)\n"
"\tcmpl\t$0x1, 0x4(%ebx)\n"
"\tjne\t1f\n"
"\tmovw\t$0x3da, %dx\n"
"2:\tinb\t%dx, %al\n"
"\tandb\t$0x8, %al\n"
"\tjne\t2b\n"
"3:\tinb\t%dx, %al\n"
"\tandb\t$0x8, %al\n"
"\tje\t3b\n"
"1:\tpushw\t%es\n"
"\tmovw\t%ds:_g_732a0, %es\t/* the DOS gas prefixes 66 itself; the host as does NOT */\n"
"\tmovl\t-0x4(%ebp), %esi\n"
"\tmovl\t$0xa0500, %edi\n"
"\tmovb\t$0xc0, %dl\n"
"\tmovl\t$0x50, %eax\n"
"\tcld\n"
"4:\tmovl\t%eax, %ecx\n"
"\t.byte 0xf3\t/* rep movsl */\n"
"\t.byte 0xa5\n"
"\tdecb\t%dl\n"
"\tje\t5f\n"
"\taddl\t$0x10, %esi\n"
"\tjmp\t4b\n"
"5:\tpopw\t%es\n"
"\tleal\t-0x10(%ebp), %esp\n"
"\tpopl\t%ebx\n"
"\tpopl\t%esi\n"
"\tpopl\t%edi\n"
"\tmovl\t%ebp, %esp\n"
"\tpopl\t%ebp\n"
"\tret\n"
/* the target's 9-B pad to the next row (0x61c3..0x61cc), as bytes */
"\t.byte 0x8d,0x36,0x8d,0xb4,0x26,0x00,0x00,0x00,0x00\n");

/* ---- 0x8fdc / 115 B: the same block copy to a caller pointer ------------- */
__asm__(
".text\n"
".globl _t_8fdc\n"
"_t_8fdc:\n"
"\tpushl\t%ebp\n"
"\tmovl\t%esp, %ebp\n"
"\tpushl\t%edi\n"
"\tpushl\t%esi\n"
"\tpushl\t%ebx\n"
"\tmovl\t0x8(%ebp), %ecx\n"
"\tmovw\t0x668(%ecx), %dx\n"
"\tmovl\t%edx, %eax\n"
"\ttestw\t%dx, %dx\n"
"\tjge\t1f\n"
"\taddw\t$0xf, %ax\n"
"1:\tandb\t$0xf0, %al\n"
"\tsubw\t%ax, %dx\n"
"\tmovl\t%edx, %eax\n"
"\tcwtl\n"
"\tmovl\t0x8(%ecx), %esi\n"
"\taddl\t%eax, %esi\n"
"\tmovw\t0x66a(%ecx), %dx\n"
"\tmovl\t%edx, %eax\n"
"\ttestw\t%dx, %dx\n"
"\tjge\t2f\n"
"\taddw\t$0xf, %ax\n"
"2:\tandb\t$0xf0, %al\n"
"\tsubw\t%ax, %dx\n"
"\tmovl\t%edx, %eax\n"
"\tcwtl\n"
"\tleal\t(%eax,%eax,4), %ebx\n"
"\tleal\t(%eax,%ebx,4), %ebx\n"
"\tshll\t$0x4, %ebx\n"
"\taddl\t%esi, %ebx\n"
"\tmovl\t%ebx, %esi\n"
"\tmovl\t0xc(%ebp), %edi\n"
"\tmovb\t$0xc0, %dl\n"
"\tmovl\t$0x50, %eax\n"
"\tcld\n"
"3:\tmovl\t%eax, %ecx\n"
"\t.byte 0xf3\t/* rep movsl */\n"
"\t.byte 0xa5\n"
"\tdecb\t%dl\n"
"\tje\t4f\n"
"\taddl\t$0x10, %esi\n"
"\tjmp\t3b\n"
"4:\tleal\t-0xc(%ebp), %esp\n"
"\tpopl\t%ebx\n"
"\tpopl\t%esi\n"
"\tpopl\t%edi\n"
"\tmovl\t%ebp, %esp\n"
"\tpopl\t%ebp\n"
"\tret\n"
"\t.byte 0xeb,0x0d\t/* the row's 2-B tail: jmp 0x905c */\n"
/* the target's 13-B pad to the next row (0x904f..0x905c), as bytes */
"\t.byte 0x90,0x90,0x90,0x90,0x90,0x90,0x90\n"
"\t.byte 0x90,0x90,0x90,0x90,0x90,0x90\n");

/* ---- 0x64ac / 116 B: the same geometry, clearing the block ---------------- */
__asm__(
".text\n"
".globl _t_64ac\n"
"_t_64ac:\n"
"\tpushl\t%ebp\n"
"\tmovl\t%esp, %ebp\n"
"\tpushl\t%edi\n"
"\tpushl\t%esi\n"
"\tpushl\t%ebx\n"
"\tmovl\t0x8(%ebp), %ecx\n"
"\tmovw\t0x668(%ecx), %dx\n"
"\tmovl\t%edx, %eax\n"
"\ttestw\t%dx, %dx\n"
"\tjge\t1f\n"
"\taddw\t$0xf, %ax\n"
"1:\tandb\t$0xf0, %al\n"
"\tsubw\t%ax, %dx\n"
"\tmovl\t%edx, %eax\n"
"\tcwtl\n"
"\tmovl\t0x8(%ecx), %ebx\n"
"\taddl\t%eax, %ebx\n"
"\tmovw\t0x66a(%ecx), %dx\n"
"\tmovl\t%edx, %eax\n"
"\ttestw\t%dx, %dx\n"
"\tjge\t2f\n"
"\taddw\t$0xf, %ax\n"
"2:\tandb\t$0xf0, %al\n"
"\tsubw\t%ax, %dx\n"
"\tmovl\t%edx, %eax\n"
"\tcwtl\n"
"\tleal\t(%eax,%eax,4), %esi\n"
"\tleal\t(%eax,%esi,4), %esi\n"
"\tshll\t$0x4, %esi\n"
"\taddl\t%ebx, %esi\n"
"\tmovl\t%esi, %edi\n"
"\tmovl\t$0x0, %eax\n"
"\tmovb\t$0xc0, %dl\n"
"\tmovl\t$0x50, %ecx\n"
"\tmovl\t%ecx, %ebx\n"
"3:\tmovl\t%ebx, %ecx\n"
"\t.byte 0xf3\t/* rep stosl */\n"
"\t.byte 0xab\n"
"\tdecb\t%dl\n"
"\tje\t4f\n"
"\taddl\t$0x10, %edi\n"
"\tjmp\t3b\n"
"4:\tleal\t-0xc(%ebp), %esp\n"
"\tpopl\t%ebx\n"
"\tpopl\t%esi\n"
"\tpopl\t%edi\n"
"\tmovl\t%ebp, %esp\n"
"\tpopl\t%ebp\n"
"\tret\n"
/* the target's 12-B pad to the next row (0x6520..0x652c), as bytes */
"\t.byte 0x8d,0xb6,0x00,0x00,0x00,0x00\n"
"\t.byte 0x8d,0xb6,0x00,0x00,0x00,0x00\n");

/* An UNPLACED one-byte symbol after the last block: gas pads the END of .text
 * with a 3-byte `8d 76 00` alignment nop, and without this anchor that pad is
 * swallowed into the last row's slice (it would land on the NEXT row's first
 * bytes).  With the anchor the pad belongs to a symbol no layout names. */
__asm__(".text\n.globl _t_pad60\n_t_pad60:\n\tnop\n");
