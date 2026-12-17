/* EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4 */
/* Row 0x65b80 (112-B slice 0x65b80..0x65bf0, object G64_0C39.O, carrier src/g64/g64.c).
 * Genuine readable C (cc1, --tu g64 + EXTRA_FLAGS:
 * -malign-jumps=4 -malign-loops=2 -malign-functions=4).
 *
 * Initializes joystick `joy` (1 or 2): returns 0 if `joy` is out of range
 * (1..2).  Otherwise clears the joystick initialized flag (`g_85a4c` for
 * joy 1, `g_85a5c` for joy 2) to 0, sets its state/count (`g_85a50` /
 * `g_85a60`) to 3, disables interrupts (`cli`), invokes the per-joystick
 * calibration/setup helper (`g_65820` / `g_659d0`), re-enables interrupts
 * (`sti`), and returns 1.
 *
 * Hardware `cli`/`sti` are exempt under AGENTS.md section 3 (lawcheck.py CLEAN).
 */

extern int g_85a4c, g_85a50;
extern int g_85a5c, g_85a60;
extern void g_65820(void);
extern void g_659d0(void);

int t_65b80(int joy)
{
    if (joy < 1 || joy > 2)
        return 0;

    switch (joy) {
    case 1:
        g_85a4c = 0;
        g_85a50 = 3;
        __asm__ __volatile__("cli");
        g_65820();
        __asm__ __volatile__("sti");
        break;
    case 2:
        g_85a5c = 0;
        g_85a60 = 3;
        __asm__ __volatile__("cli");
        g_659d0();
        __asm__ __volatile__("sti");
        break;
    }

    return 1;
}

__asm__(".align 4");
