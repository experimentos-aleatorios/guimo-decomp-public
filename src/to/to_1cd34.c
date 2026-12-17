/* Row 0x1cd34..0x1cd74 (64 B = 0x40): retires TO_1370.O (0x1cd34..0x1cd68,
 * 52 B) and G75_0020.O (0x1cd68..0x1cd74, 12 B).
 *
 * Updates the actor's ground/contact flag at +0x214 via map-cell attribute
 * decoder g_108d0 (0x108d0): a return value of 1 sets flag = 1, and a second
 * query returning 0 clears flag = 0.
 *
 * The 12-B tail at 0x1cd68..0x1cd74 is:
 *   0x1cd68..0x1cd69: `pop %ebx; ret` (5b c3) — epilogue of t_1cd34
 *   0x1cd6a..0x1cd6b: `lea (%esi),%esi` (8d 36) — gas 2.7 `.align 2` (4-B) pad
 *   0x1cd6c..0x1cd73: `0x3fe5555555555555` (IEEE-754 double 2.0/3.0) — the
 *                     `.text` constant-pool entry loaded by adjacent t_1cd74
 *                     (`fldl 0x1cd6c`, `src/g64/g64_1cd74.cpp`).
 *
 * Under DJGPP GCC 2.7.2.1 COFF (no .rodata), `const double t_1cd6c = 2.0/3.0;`
 * is emitted directly in `.text` after `.align 2`, producing the exact 64-B
 * span 0x1cd34..0x1cd74 with zero inline assembly and zero EXTRA_FLAGS.
 */
/* EXTRA_FLAGS: */

struct Actor {
    char pad[0x214];
    int contact_flag;
};

extern int g_108d0(void *self);

void t_1cd34(struct Actor *self)
{
    if (g_108d0(self) == 1)
        self->contact_flag = 1;
    if (g_108d0(self) == 0)
        self->contact_flag = 0;
}

/* Constant-pool double 2.0/3.0 at 0x1cd6c, loaded by t_1cd74 (fldl 0x1cd6c).
 * Named t_1cd6c to avoid colliding with linker-script absolute _g_1cd6c. */
const double t_1cd6c = 2.0 / 3.0;
