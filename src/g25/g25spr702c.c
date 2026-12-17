/* g25spr702c.c -- recovered C body for row 0x702c (2,586 B, src/g25).
 *
 * Separate TU on purpose.  The target keeps a frame pointer (`push %ebp;
 * mov %esp,%ebp; push %esi; push %ebx`) and the pinned cc1 2.7.2.1 emits that
 * only under -fno-omit-frame-pointer.  The G25 TU (src/g25/g25.c) cannot take
 * that flag: recompiling it at -fno-omit changes _g25_pad0, _t_09940 and
 * _t_09ec0 (probes/m63_37f0/instruments/frameflag_m63.py measures 3
 * functions), so this row is carried by its own module compiled with
 * src/g25/flags_min.opt, exactly like g25blit37.c / g25min.c / g25ctor.c.
 *
 * WHAT IT DOES (read off the target's own bytes at 0x702c..0x7a46):
 * the three-sprite stepper, the sibling of the 0x6dfc wheel stepper in
 * g25steer.c.  In mode 1 each of the three sprites is drawn with g_652c(p,
 * frame-image, x, y, dx >= 0, 0), then every sprite advances by (dx,dy); when
 * the shared 0x7cbc timer is zero the frame index steps and wraps at 0x7cb8.
 * Four field-edge clamps follow, each re-seeding the position from the
 * scrolling random table 0x7512c (PICK), choosing a new frame index, and
 * re-deriving the direction signs from the new position.  The non-1 mode runs
 * the same update/clamp loop without the draw.  Finally the shared timer
 * 0x7cbc is decremented and wraps to 7.
 *
 * PICK is the scrolling-table generator: PICK(divisor, bias) returns
 * (table[index] % divisor) - bias and advances the index, wrapping it to 0
 * (and the table to [0]) once it passes 0x3fff.
 *
 * THE LOOP-NOTE LAW (measured, round sw02_702c): the three helper blocks
 * (SETSIGNS, ADVFRAME, UPDATE) MUST be written as GNU statement expressions
 * `({ ... })`, never as `do { ... } while (0)`.  The do/while form makes
 * stmt.c emit NOTE_INSN_LOOP_BEG/CONT/END around every expansion, so loop.c
 * find_and_verify_loops treats each expansion as a loop and moves the
 * SETSIGNS `ADY = -1` then-block out of line (inverting the test).  The
 * jumpwhy instrument measures 9 `loopmove` tags with the do/while form and 0
 * with the statement-expression form; the exact target layout follows.
 *
 * The arrays mirror the target's own offsets:
 *   0x7c7c x, 0x7c94 y, 0x7c88 dx, 0x7ca0 dy,
 *   0x7cac frame index, 0x7cc0 frame-image table,
 *   0x7cb8 frame count, 0x7cbc shared frame timer.
 * p+0x60c is the field width, p+0x668/p+0x66a the signed origin x/y.
 * g_8512c is the scrolling-table cursor, g_7512c the dword table.
 *
 * READABLE C, NOT recovered original source.
 * Authority: probes/sw02_702c/screen.py -> RESULT: PASS, differing: 0.
 */
extern int g_8512c;
extern int g_7512c[];
extern void g_652c(char *p, int img, int x, int y, int flip, int zero);

#define PICK(n, c) ({ int _d = (n); int _r; \
    if (g_8512c <= 0x3fff) _r = g_7512c[g_8512c++] % _d - (c); \
    else { g_8512c = 0; _r = g_7512c[0] % _d - (c); } \
    _r; })

/* literal divisor: no `_d` pre-binding, so each PICK arm owns `% 0xe1`. */
#define PICKL(c) ({ int _r; \
    if (g_8512c <= 0x3fff) _r = g_7512c[g_8512c++] % 0xe1 - (c); \
    else { g_8512c = 0; _r = g_7512c[0] % 0xe1 - (c); } \
    _r; })

#define AX(i)   (((int *)(p + 0x7c7c))[i])
#define AY(i)   (((int *)(p + 0x7c94))[i])
#define ADX(i)  (((int *)(p + 0x7c88))[i])
#define ADY(i)  (((int *)(p + 0x7ca0))[i])
#define AFR(i)  (((int *)(p + 0x7cac))[i])

/* Re-derive the two direction signs from the newly seeded position. */
#define SETSIGNS(i) ({ \
    if (AX(i) > (*(int *)(p + 0x60c) >> 1)) ADX(i) = -1; \
    else ADX(i) = 1; \
    if (AY(i) > 0x64) ADY(i) = -1; \
    else ADY(i) = 1; \
})

/* Advance the frame index once per 0x7cbc-zero tick, wrapping at count. */
#define ADVFRAME(i) ({ \
    if (AFR(i) == *(int *)(p + 0x7cb8) - 1) AFR(i) = 0; \
    else AFR(i) += 1; \
})

/* One sprite's update + the four edge clamps (mode-independent body). */
#define UPDATE(i) ({ \
    AX(i) += ADX(i); \
    AY(i) += ADY(i); \
    if (*(int *)(p + 0x7cbc) == 0) ADVFRAME(i); \
    if (AX(i) < -0x19) { \
        AY(i) = PICKL(0x19); \
        AX(i) = *(int *)(p + 0x60c) - 1; \
        AFR(i) = PICK(*(int *)(p + 0x7cb8), 0); \
        SETSIGNS(i); \
    } \
    if (AX(i) >= *(int *)(p + 0x60c)) { \
        AY(i) = PICKL(0x19); \
        AX(i) = -0x19; \
        AFR(i) = PICK(*(int *)(p + 0x7cb8), 0); \
        SETSIGNS(i); \
    } \
    if (AY(i) < -0x19) { \
        AY(i) = 0xc7; \
        AX(i) = PICK(*(int *)(p + 0x60c) + 0x19, 0x19); \
        AFR(i) = PICK(*(int *)(p + 0x7cb8), 0); \
        SETSIGNS(i); \
    } \
    if (AY(i) > 0xc7) { \
        AY(i) = -0x19; \
        AX(i) = PICK(*(int *)(p + 0x60c) + 0x19, 0x19); \
        AFR(i) = PICK(*(int *)(p + 0x7cb8), 0); \
        SETSIGNS(i); \
    } \
})

void t_702c(char *p, int mode)
{
    int i;

    if (mode == 1) {
        for (i = 0; i <= 2; i++) {
            if (ADX(i) < 0)
                g_652c(p,
                       ((int *)(p + 0x7cc0))[AFR(i)],
                       *(short *)(p + 0x668) + AX(i),
                       *(short *)(p + 0x66a) + AY(i),
                       0, 0);
            else
                g_652c(p,
                       ((int *)(p + 0x7cc0))[AFR(i)],
                       *(short *)(p + 0x668) + AX(i),
                       *(short *)(p + 0x66a) + AY(i),
                       1, 0);
            UPDATE(i);
        }
    } else {
        for (i = 0; i <= 2; i++)
            UPDATE(i);
    }

    if (--*(int *)(p + 0x7cbc) < 0)
        *(int *)(p + 0x7cbc) = 7;
}
