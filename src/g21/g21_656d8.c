/* EXTRA_FLAGS: -fvolatile */
/* Row 0x656d8 (68 B, 0x656d8..0x6571c, object G21_656D.O, retired src/g21/g21.c).
 *
 * Timer slot period/counter setter for the 8-entry DPMI IRQ0 timer table at
 * 0x859ec (guarded by the timer-installed flag at 0x859dc).  When the timer
 * subsystem is active, `idx <= 7`, the slot's current period is non-negative,
 * and `val >= 0`, stores `val` into `counter` (+0x8), reloads `counter`, and
 * stores it into `period` (+0x4).
 *
 * Compiler flag note: in the original 1997 timer TU (alongside IRQ0 handler
 * 0x65180 and timer release 0x65728), the timer table at 0x859ec is shared
 * with the hardware timer ISR.  GCC 2.7.2.1's `-fvolatile` treats pointer
 * dereferences as volatile (reproducing the non-folded period load and the
 * post-store reload of `counter`) while leaving direct global access to
 * `g_859dc` non-volatile (`cmpb $0x0, 0x859dc`), with zero `volatile`
 * keywords in C.
 */

extern unsigned char g_859dc;

typedef struct {
    void (*fn)(void);   /* +0x0  timer callback (invoked by IRQ0 handler 0x65180) */
    int period;         /* +0x4  reload period (< 0 marks slot inactive)          */
    int counter;        /* +0x8  countdown ticks remaining                        */
} TimerSlot;            /* 12 B */

extern TimerSlot g_859ec[8];

void t_656d8(unsigned idx, int val)
{
    TimerSlot *tbl;
    TimerSlot *ent;
    int ofs;

    if (!g_859dc || idx > 7)
        return;
    ofs = idx * sizeof(TimerSlot);
    tbl = g_859ec;
    if (tbl[idx].period < 0 || val < 0)
        return;
    ent = (TimerSlot *)((char *)tbl + ofs);
    ent->counter = val;
    tbl[idx].period = ent->counter;
}
