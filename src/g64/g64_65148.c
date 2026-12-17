/* Row 0x65148 Object B head (192 B: 0x65148..0x65208, retired from src/g64/g64.c).
 * Plain C (cc1, src/g25/gcc.opt + src/g64/flags_65148.opt).
 * IRQ0 / 8253 PIT 1000 Hz timer ISR paired with src/g61/g61_65208.cpp.
 * Hardware `cli` is exempt under AGENTS.md section 3 (lawcheck.py CLEAN).
 */
#include <pc.h>

extern unsigned char g_859dd;
extern int g_859e0;
extern int g_859e4;

struct timer_slot {
    void (*cb)(void);
    int period;
    int counter;
};
extern struct timer_slot g_859ec[8];

void t_65148(void)
{
    int rem;
    int i;

    __asm__ __volatile__("cli");
    if (g_859dd == 1) {
        outportb(0x43, 0x36);
        outportb(0x40, 0xa9);
        outportb(0x40, 0x04);
        outportb(0x20, 0x20);
        return;
    }
    g_859dd = 1;
    ++g_859e4;
    rem = g_859e0;
    i = 0;
    while (rem > 0) {
        if (g_859ec[i].period >= 0) {
            rem--;
            --g_859ec[i].counter;
            if (g_859ec[i].counter <= 0) {
                g_859ec[i].cb();
                g_859ec[i].counter = g_859ec[i].period;
            }
        }
        i++;
    }
    outportb(0x20, 0x20);
    g_859dd = 0;
}

void t_651f8(void)
{
}

const float c_651fc = 0.001f;
const float c_65200 = 1000.0f;

__asm__(".align 4");
