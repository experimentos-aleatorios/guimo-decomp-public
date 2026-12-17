/* cand_r1.c -- readable reconstruction of row 0x5d020 (16 B).
 *
 * At this address the tail of the preceding function is still visible: a
 * `ret` followed by a short `jmp` over the following alignment NOPs.  The
 * remaining NOPs pad the section up to the next real function at 0x5d030.
 * An empty external C function therefore emits just the `ret`, and the single
 * trailing layout alignment pad fills the rest with the assembler's NOPs.
 */
void t_5d020(void) {}
__asm__(".align 4");
