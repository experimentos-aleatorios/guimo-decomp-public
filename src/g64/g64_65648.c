/* EXTRA_FLAGS: -fvolatile-global -malign-jumps=4 -malign-loops=2 -malign-functions=4 */
/* Row 0x65648 (144-B slice 0x65648..0x656d8, object G64_0F65.O, carrier src/g64/g64.c).
 * Genuine readable C (cc1, --tu g64 + EXTRA_FLAGS matching src/g64/flags_65148.opt).
 *
 * Registers a periodic timer callback `fn` with period `period` into the first
 * free slot (`period < 0`) of the 8-entry timer table `g_859ec[8]` (shared with
 * the IRQ 0 timer ISR `t_65148` in `src/g64/g64_65148.c`).  Returns the slot
 * index (0..7) on success, or -1 if the custom PIT timer is not active
 * (`g_859dc == 0`), the active count `g_859e0` exceeds 7, or no slot is free.
 */

struct timer_slot {
    void (*fn)(void);
    int period;
    int counter;
};

extern unsigned char g_859dc;
extern int g_859e0;
extern struct timer_slot g_859ec[8];

int t_65648(void (*fn)(void), int period)
{
    const unsigned char *active = &g_859dc;
    int i;

    if (!*active || g_859e0 > 7)
        return -1;

    for (i = 0; i <= 7; i++) {
        if (g_859ec[i].period < 0) {
            g_859ec[i].fn = fn;
            g_859ec[i].period = period;
            g_859ec[i].counter = period;
            g_859e0++;
            return i;
        }
    }

    return -1;
}

__asm__(".align 4");
