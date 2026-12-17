/* EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4 */
/* row 0x65208: one-shot 8253 PIT timer / DPMI interrupt-chain initialisation.
 *
 * Compiled as C++ (cc1plus) with -malign-jumps=4 -malign-loops=2 -malign-functions=4.
 * Port I/O uses DJGPP <pc.h> inline outportb(); code selector read uses _my_cs().
 * Trailing 26 B (0x6534e..0x65367) are the .text float/double pool for the next
 * function 0x65368 (3600.0f, 60.0f, 18.2067597) plus its 16-B entry alignment pad.
 *
 * NOTE on cli (0xfa at 0x6521c) and sti (0xfb at 0x65345):
 * GCC 2.7.2.1 i386.md has no C construct that emits hardware `cli`/`sti` without
 * inline asm (and DJGPP <dos.h> disable()/enable() are libc calls, not inline).
 * With __asm__ __volatile__("cli") / __asm__ __volatile__("sti") (exempt under
 * standard lawcheck as asm_hw=2, rejected under --strict-code), this body matches
 * 352/352 bytes (differing: 0, RESULT: PASS).  Without them (under --strict-code),
 * the 2 missing 1-byte opcodes shift offsets after +0x14.
 */
extern "C" {
#include <pc.h>
#include <sys/segments.h>

extern void g_67c3c(void *dst, int n);
extern void g_67c94(void *start, int n);
extern void g_680dc(int n, void *ptr);
extern void g_67ee0(int n, void *ptr);

extern unsigned char g_859dc;
extern unsigned char g_859dd;
extern int g_859e0;
extern int g_859e4;
extern int g_859e8;
struct timer_slot {
    int a;
    int b;
    int c;
};
extern struct timer_slot g_859ec[];
extern float g_859d0;
extern float g_859d4;
extern float g_859d8;
extern float g_651fc;
extern float g_65200;
extern int g_86ff4;
extern unsigned short g_86ff8;
extern unsigned char g_86fe0[];
extern unsigned char g_87000[];
extern unsigned char g_65148[];
extern unsigned char g_651f8[];

void t_65208(void)
{
    int count;
    unsigned int divisor;
    unsigned int per;
    float t;
    long double lt;

    if (g_859dc == 1)
        return;

    __asm__ __volatile__("cli");

    g_67c3c(&g_859e4, 4);
    g_67c3c(g_87000, 0x34);
    g_67c3c(g_859ec, 0x60);
    g_67c3c(&g_859e0, 4);
    g_67c3c(&g_859dd, 1);

    g_67c94(g_65148, (int)(g_651f8 - g_65148));

    g_680dc(8, g_86fe0);
    g_86ff4 = 0x65148;
    g_86ff8 = _my_cs();
    g_67ee0(8, (void *)0x86ff0);

    divisor = 1000;
    for (count = 0; count <= 3; count++) {
        outportb(0x43, 0x36);
        per = 0x1234dcU / divisor;
        outportb(0x40, per & 0xff);
        outportb(0x40, per >> 8);
    }

    g_859dc = 1;
    t = (float)divisor;
    lt = t;
    g_859d8 = t;
    g_859d0 = g_651fc * t;
    g_859d4 = (long double)g_65200 / lt;

    g_859e4 = 0;
    g_859e8 = 0;
    g_859e0 = 0;

    count = 0;
    while (1) {
        g_859ec[count].b = -1;
        count++;
        if (count > 7)
            break;
    }
    __asm__ __volatile__("sti");
}

extern const float c_65350 = 3600.0f;
extern const float c_65354 = 60.0f;
extern const double c_65358 = 18.2067597;
void _pad_65368(void) {}
}
