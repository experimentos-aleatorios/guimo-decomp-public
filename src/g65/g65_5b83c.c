/* Readable reconstruction of row 0x5b83c.
 *
 * The row is a packed table of NUL-terminated resource filenames that the
 * target keeps inline in .text (this COFF toolchain has no .rodata).  An
 * externally visible C const array is emitted into .text under its symbol
 * name, which reproduces the layout byte for byte.  The leading 0xc3 is
 * the last byte of the literal in the preceding slice.
 */
const char t_5b83c[160] =
    "\303FINAL00.SPR\0FINAL01.SPR\0INTRO00.SPR\0INTRO01.SPB\0"
    "INTRO00\0INTRO00.RGB\0FINAL00.RGB\0FINAL01.RGB\0"
    "JACKFONT.SPB\0pause.wav\0FINAL.TXT\0CREDITS.TXT\0"
    "FINAL.MOD\0CREDITS.MOD";
