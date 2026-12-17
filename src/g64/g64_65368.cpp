/* EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4 */
/* Row 0x65368 (208-B slice 0x65368..0x65438, object G64_1C89.O, carrier src/g64/g64.c).
 * Genuine readable C++ (`extern "C"`, cc1plus, --tu g64 + EXTRA_FLAGS:
 * -malign-jumps=4 -malign-loops=2 -malign-functions=4).
 *
 * Timer teardown (paired with `src/g61/g61_65208.cpp`): if the custom PIT timer
 * is active (`g_859dc == 1`), disables interrupts (`cli`), resets 8253 PIT
 * channel 0 to 18.2 Hz (mode 3, divisor 0x0000, written 4 times), restores the
 * saved IRQ 0 protected-mode vector (`g_86fe0`) via `g_680f0(8, g_86fe0)`,
 * re-enables interrupts (`sti`), reads the CMOS/RTC time (`g_65598`), converts
 * `((hour * 3600.0f) + (min * 60.0f) + sec) * 18.2067597` to BIOS clock ticks
 * and sets the BIOS tick count via `g_6a730(1, ticks)`, then clears `g_859dc`
 * and restores the default 18.2067597 Hz timing constants (`g_859d8`,
 * `g_859d0`, `g_859d4`).
 *
 * NOTE on cli (0xfa at 0x65378) and sti (0xfb at 0x653a4):
 * GCC 2.7.2.1 i386.md has no C/C++ construct that emits hardware `cli`/`sti`
 * without inline asm (DJGPP <dos.h> disable()/enable() are libc calls, not
 * inline).  `__asm__ __volatile__("cli")` / `__asm__ __volatile__("sti")` are
 * exempt under standard `lawcheck.py` (asm_hw=2, CLEAN) per AGENTS.md §3, and
 * rejected under `lawcheck.py --strict-code`.
 */
extern "C" {
#include <pc.h>

extern unsigned char g_859dc;
extern float g_859d8;
extern float g_859d0;
extern float g_859d4;
extern unsigned char g_86fe0[];

extern const float g_65350;
extern const float g_65354;
extern const double g_65358;

extern void g_680f0(int, void *);
extern char *g_65598(void);
extern void g_6a730(int, unsigned long);

void t_65368(void)
{
    int i;
    char *t;

    if (g_859dc == 1) {
        __asm__ __volatile__("cli");
        for (i = 0; i <= 3; i++) {
            outportb(0x43, 0x36);
            outportb(0x40, 0);
            outportb(0x40, 0);
        }
        g_680f0(8, g_86fe0);
        __asm__ __volatile__("sti");
        t = g_65598();
        g_6a730(1, (unsigned long)(((t[0] * g_65350) + (t[1] * g_65354) + t[2]) * g_65358));
        g_859dc = 0;
        g_859d8 = 18.2067597f;
        g_859d0 = 18.2067597f * 0.001f;
        g_859d4 = 1000.0f / 18.2067597f;
    }
}

__asm__(".align 4");
}
