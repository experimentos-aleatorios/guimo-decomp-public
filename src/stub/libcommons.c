/* src/stub/libcommons.c — the COMMON symbols of archive members that the
 * scatter plan places as TEXT-ONLY slices.
 *
 * Round `s22_stubs` (item S22).  MEASURED law: placing an archive member as a
 * `.text` slice keeps the bytes and DROPS the member's COMMON definitions, and
 * ld allocates `*(COMMON)` in OBJECT-LOAD order — so a dropped common both
 * vanishes from `.bss` and shifts every common allocated after it.  The
 * observable here is `end`: the target's own value is 0x8b29c, the s21_ctime
 * image read 0x8b298 (4 B = exactly `libc.a(setmode.o)`'s
 * `__setmode_stdio_hook`), and crt0's `<symbol>+0` operand for `end` differed
 * from the target by that 4 in ONE byte (imgstat L11: 1 differing of 1,192).
 *
 * Why `setmode.o` has no commons in the link while `d0e01.o`/`d0300_z.o` do:
 * those two are sliced by `coffsplit.py split`, which carries the symbol table;
 * `setmode.o`'s slot in the target is 0xdc B against the member's 0xe4 B, so
 * round `s21_ctime` placed its first 0xdc bytes with a hand-built slice that
 * kept `.text` only.
 *
 * The allocation ORDER is the target's own (re-derived from the link map of the
 * `s21_bss` image, whose crt0 compare is 0 differing of 1,192):
 *
 *     0x8b248 LC_004 (npxsetup) 4      0x8b288 __dpmi_error   (d0e01)  2
 *     0x8b24c LC_005 (crt1)     0x14   0x8b28c __dpmi_int_*   (d0300_z) 6
 *     0x8b260 infostrc          0x28   0x8b294 errno                   4
 *     0x8b298 __setmode_stdio_hook      4        end = 0x8b29c
 *
 * which is why the driver appends `errno.o COMMONS.O` at the END of LINK.RSP
 * (`COMMONS_TAIL`): a command-line object's commons are allocated where the
 * object sits, before the archive is scanned.
 *
 * A TENTATIVE definition (no initialiser) is what emits COMMON in gcc 2.7.2; an
 * initialiser would emit `.data` plus a fixup — a byte this source does not own.
 * The object carries no `.text`/`.data`/`.bss` of its own (the driver refuses a
 * tail object whose `.text` is non-zero).
 */
int __setmode_stdio_hook;   /* COMMON 4, exactly libc.a(setmode.o)'s own */
