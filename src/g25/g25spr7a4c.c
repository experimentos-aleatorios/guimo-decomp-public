/* g25spr7a4c.c -- recovered C body for row 0x7a4c (2,554 B, src/g25).
 *
 * Separate TU on purpose.  The target keeps a frame pointer (`push %ebp;
 * mov %esp,%ebp; push %esi; push %ebx`) and the pinned cc1 2.7.2.1 emits that
 * only under -fno-omit-frame-pointer.  The G25 TU (src/g25/g25.c) cannot take
 * that flag: recompiling it at -fno-omit changes _g25_pad0, _t_09940 and
 * _t_09ec0 (probes/m63_37f0/instruments/frameflag_m63.py measures 3
 * functions), so this row is carried by its own module compiled with
 * src/g25/flags_min.opt, exactly like g25blit37.c / g25min.c / g25ctor.c /
 * g25spr702c.c / g25spr844c.c.
 *
 * WHAT IT DOES (read off the target's own bytes at 0x7a4c..0x8446): the
 * two-element steer/wheel sprite stepper, the direct sibling of the landed
 * 0x844c row (src/g25/g25spr844c.c), one 0x40-byte object block lower
 * (0x7cd8.. instead of 0x7d18..).  In mode 1 each element is drawn with
 * g_652c(p, frame-image, x, y, dx >= 0, 1), then every element advances by
 * (dx,dy); when the shared 0x7d04 timer is zero the frame index steps and
 * wraps at 0x7d00.  Four field-edge clamps follow, each re-seeding the
 * position from the scrolling random table 0x7512c (PICK), choosing a new
 * frame index, and re-deriving the direction signs from the new position.
 * The non-1 mode runs the same update/clamp loop without the draw.  Finally
 * the shared timer 0x7d04 is decremented and wraps to 7.
 *
 * The two loops are NOT symmetric (measured): the mode-1 `x >= bound` clamp
 * uses rnd%200 with no bias and its `y > 199` clamp uses rnd%bound; the
 * non-1 clamps use rnd%225-25 and rnd%(bound-25)+25 instead.
 *
 * PICK is the scrolling-table generator: PICK(divisor, bias) returns
 * (table[index] % divisor) - bias and advances the index, wrapping it to 0
 * (and the table to [0]) once it passes 0x3fff.
 *
 * THE LOOP-NOTE LAW (measured, round sw02_702c): the helper blocks
 * (SETSIGNS, ADVFRAME, UPDATE1/UPDATE2) MUST be written as GNU statement
 * expressions `({ ... })`, never as `do { ... } while (0)`.  The do/while form
 * makes stmt.c emit NOTE_INSN_LOOP_BEG/CONT/END around every expansion, so
 * loop.c find_and_verify_loops treats each expansion as a loop and moves the
 * SETSIGNS `ADY = -1` then-block out of line (inverting the test).  The exact
 * target layout follows.
 *
 * The arrays mirror the target's own offsets:
 *   0x7cd8 x, 0x7ce0 dx, 0x7ce8 y, 0x7cf0 dy,
 *   0x7cf8 frame index, 0x7d00 frame count,
 *   0x7d04 shared timer, 0x7d08 frame-image table.
 * p+0x60c is the field width, p+0x668/p+0x66a the signed origin x/y.
 * g_8512c is the scrolling-table cursor, g_7512c the dword table.
 *
 * READABLE C, NOT recovered original source.
 * Authority: probes/sw07_7a4c/screen.py -> RESULT: PASS, differing: 0.
 *
 * Derived from the target bytes at 0x7a4c..0x8445 (tools/gd/diswin.py), NOT
 * from the generated `_t_07a4c` byte carrier.  The row is the two-element
 * steer/wheel sprite stepper, the direct sibling of the landed 0x844c row
 * (src/g25/g25spr844c.c) one 0x40-byte block lower:
 *   0x7cd8 x, 0x7ce0 dx, 0x7ce8 y, 0x7cf0 dy,
 *   0x7cf8 frame index, 0x7d00 frame count, 0x7d04 shared timer/state,
 *   0x7d08 frame-image table.  p+0x60c is the field bound, p+0x668/p+0x66a
 *   the signed origin x/y.  The pseudo-random source is the scrolling table
 *   g_7512c with cursor g_8512c (wraps at 0x3fff, re-uses table[0]).
 *
 * In mode 1 every element is drawn with g_652c(p, image, x, y, dx >= 0, 1)
 * and then updated; the non-1 mode runs the same update without the draw.
 * Both loops are two source *asymmetric* update bodies (measured): the mode-1
 * `x >= bound` clamp uses %200 with no bias, and its `y > 199` clamp uses
 * %bound; the non-1 clamp uses %225-25 and %(bound-25)+25 instead.  The
 * shared timer p+0x7d04 is decremented at the end and wraps to 7.
 *
 * READABLE C, NOT the original source.  The screen is the only authority.
 */
extern int g_8512c;
extern int g_7512c[];
extern void g_652c(char *p, int img, int x, int y, int flip, int remap);

/* Scrolling-table pick: (table[cursor] % n) - bias, cursor wraps to 0. */
#define PICK(n, c) ({ int _d = (n); int _r; \
    if (g_8512c <= 0x3fff) _r = g_7512c[g_8512c++] % _d - (c); \
    else { g_8512c = 0; _r = g_7512c[0] % _d - (c); } \
    _r; })

/* Literal divisor 0xe1 (225): keeps each PICK arm's own `% 0xe1`. */
#define PICKL(c) ({ int _r; \
    if (g_8512c <= 0x3fff) _r = g_7512c[g_8512c++] % 0xe1 - (c); \
    else { g_8512c = 0; _r = g_7512c[0] % 0xe1 - (c); } \
    _r; })

/* Literal divisor 0xc8 (200): the mode-1 x>=bound re-seed. */
#define PICK200(c) ({ int _r; \
    if (g_8512c <= 0x3fff) _r = g_7512c[g_8512c++] % 0xc8 - (c); \
    else { g_8512c = 0; _r = g_7512c[0] % 0xc8 - (c); } \
    _r; })

#define AX(i)   (((int *)(p + 0x7cd8))[i])
#define ADX(i)  (((int *)(p + 0x7ce0))[i])
#define AY(i)   (((int *)(p + 0x7ce8))[i])
#define ADY(i)  (((int *)(p + 0x7cf0))[i])
#define AFR(i)  (((int *)(p + 0x7cf8))[i])

/* Re-derive both direction signs from the newly seeded position. */
#define SETSIGNS(i) ({ \
    if (AX(i) > (*(int *)(p + 0x60c) >> 1)) ADX(i) = -1; \
    else ADX(i) = 1; \
    if (AY(i) > 0x64) ADY(i) = -1; \
    else ADY(i) = 1; \
})

/* Advance the frame index when the shared timer is zero, wrapping at count. */
#define ADVFRAME(i) ({ \
    if (AFR(i) == *(int *)(p + 0x7d00) - 1) AFR(i) = 0; \
    else AFR(i) += 1; \
})

/* mode == 1 update (after the draw). */
#define UPDATE1(i) ({ \
    AX(i) += ADX(i); \
    AY(i) += ADY(i); \
    if (*(int *)(p + 0x7d04) == 0) ADVFRAME(i); \
    if (AX(i) < -0x19) { \
        AY(i) = PICKL(0x19); \
        AX(i) = *(int *)(p + 0x60c) - 1; \
        AFR(i) = PICK(*(int *)(p + 0x7d00), 0); \
        SETSIGNS(i); \
    } \
    if (AX(i) >= *(int *)(p + 0x60c)) { \
        AY(i) = PICK200(0); \
        AX(i) = -0x19; \
        AFR(i) = PICK(*(int *)(p + 0x7d00), 0); \
        SETSIGNS(i); \
    } \
    if (AY(i) < -0x19) { \
        AY(i) = 0xc7; \
        AX(i) = PICK(*(int *)(p + 0x60c) + 0x19, 0x19); \
        AFR(i) = PICK(*(int *)(p + 0x7d00), 0); \
        SETSIGNS(i); \
    } \
    if (AY(i) > 0xc7) { \
        AY(i) = -0x19; \
        AX(i) = PICK(*(int *)(p + 0x60c), 0); \
        AFR(i) = PICK(*(int *)(p + 0x7d00), 0); \
        SETSIGNS(i); \
    } \
})

/* mode != 1 update (no draw). */
#define UPDATE2(i) ({ \
    AX(i) += ADX(i); \
    AY(i) += ADY(i); \
    if (*(int *)(p + 0x7d04) == 0) ADVFRAME(i); \
    if (AX(i) < -0x19) { \
        AY(i) = PICKL(0x19); \
        AX(i) = *(int *)(p + 0x60c) - 1; \
        AFR(i) = PICK(*(int *)(p + 0x7d00), 0); \
        SETSIGNS(i); \
    } \
    if (AX(i) >= *(int *)(p + 0x60c)) { \
        AY(i) = PICKL(0x19); \
        AX(i) = -0x19; \
        AFR(i) = PICK(*(int *)(p + 0x7d00), 0); \
        SETSIGNS(i); \
    } \
    if (AY(i) < -0x19) { \
        AY(i) = 0xc7; \
        AX(i) = PICK(*(int *)(p + 0x60c) - 0x19, -0x19); \
        AFR(i) = PICK(*(int *)(p + 0x7d00), 0); \
        SETSIGNS(i); \
    } \
    if (AY(i) > 0xc7) { \
        AY(i) = -0x19; \
        AX(i) = PICK(*(int *)(p + 0x60c) + 0x19, 0x19); \
        AFR(i) = PICK(*(int *)(p + 0x7d00), 0); \
        SETSIGNS(i); \
    } \
})

void t_07a4c(char *p, int mode)
{
    int i;

    if (mode == 1) {
        for (i = 0; i <= 1; i++) {
            if (ADX(i) < 0)
                g_652c(p,
                       ((int *)(p + 0x7d08))[AFR(i)],
                       *(short *)(p + 0x668) + AX(i),
                       *(short *)(p + 0x66a) + AY(i),
                       0, 1);
            else
                g_652c(p,
                       ((int *)(p + 0x7d08))[AFR(i)],
                       *(short *)(p + 0x668) + AX(i),
                       *(short *)(p + 0x66a) + AY(i),
                       1, 1);
            UPDATE1(i);
        }
    } else {
        for (i = 0; i <= 1; i++)
            UPDATE2(i);
    }

    if (--*(int *)(p + 0x7d04) < 0)
        *(int *)(p + 0x7d04) = 7;
}
