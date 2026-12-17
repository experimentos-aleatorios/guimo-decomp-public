/* EXTRA_FLAGS: -fvolatile-global */
/* Row 0x65e80 (540-B slice 0x65e80..0x6609c, object G64_6265.O, carrier src/g64/g64.c).
 * Genuine readable C (cc1, --tu g64 flags + EXTRA_FLAGS: -fvolatile-global).
 *
 * Reads the calibrated state of joystick `joy` (1 or 2) into six int output
 * flags (`up`, `down`, `left`, `right`, `btn1`, `btn2`).  If `joy` is out of
 * range or the selected joystick is not initialized (`g_85a4c` for joy 1,
 * `g_85a5c` for joy 2), clears all six outputs to 0 and returns 0.
 *
 * Otherwise copies the button states (`g_85a6c`/`g_85a70` for joy 1,
 * `g_85a94`/`g_85a98` for joy 2) and compares the current Y/X axis readings
 * (`g_85a78`/`g_85a74` for joy 1, `g_85aa0`/`g_85a9c` for joy 2) against the
 * 0.7 (`g_65e70`) and 1.3 (`g_65e78`) dead-zone thresholds of the calibrated
 * center values (`g_85a80`/`g_85a7c` for joy 1, `g_85aa8`/`g_85aa4` for joy 2),
 * returning 1.
 */

extern const double g_65e70, g_65e78;

extern int g_85a4c, g_85a5c;
extern int g_85a6c, g_85a70, g_85a74, g_85a78, g_85a7c, g_85a80;
extern int g_85a94, g_85a98, g_85a9c, g_85aa0, g_85aa4, g_85aa8;

int t_65e80(int joy, int *up, int *down, int *left, int *right, int *btn1, int *btn2)
{
    if (joy < 1 || joy > 2) {
    fail:
        *up = *down = *left = *right = *btn1 = *btn2 = 0;
        return 0;
    }

    if (joy == 1) {
        double lo, hi;
        int v, c;
        if (!g_85a4c)
            goto fail;
        *btn1 = g_85a6c;
        *btn2 = g_85a70;
        v = g_85a78;
        c = g_85a80;
        lo = g_65e70;
        *up = (v < c * lo);
        v = g_85a78;
        c = g_85a80;
        hi = g_65e78;
        *down = (v > c * hi);
        *left = (g_85a74 < g_85a7c * lo);
        *right = (g_85a74 > g_85a7c * hi);
    } else {
        double lo, hi;
        int v, c;
        if (!g_85a5c)
            goto fail;
        *btn1 = g_85a94;
        *btn2 = g_85a98;
        v = g_85aa0;
        c = g_85aa8;
        lo = g_65e70;
        *up = (v < c * lo);
        v = g_85aa0;
        c = g_85aa8;
        hi = g_65e78;
        *down = (v > c * hi);
        *left = (g_85a9c < g_85aa4 * lo);
        *right = (g_85a9c > g_85aa4 * hi);
    }
    return 1;
}
