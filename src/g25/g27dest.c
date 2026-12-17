/* g27dest.c -- M5 round m25_537ec: a CARRIER TU for ONE recovered function,
 * the 396-B destructor at 0x537ec.
 *
 * WHY ITS OWN TU.  The g27.c block _t_537ec transcribed the target's 396 B
 * including the compiler's own loop-alignment pads: five 1-byte `nop`s before
 * the five counted-array loops (gas `.align 2` fill), so each loop head lands
 * on a 4-byte boundary of the target IMAGE (0x5384c, 0x53880, 0x538a8,
 * 0x538d0, 0x53918).  Inside g27.c the block sits at object offset 0xD5A1
 * (1 mod 4), not the target vaddr 0x537ec (0 mod 4), so a C body there would
 * re-pad from a different alignment.  The carrier TU places the function at
 * object offset 0x10 (0 mod 4) via the m06 law: an empty pad0 + `.balign 16`
 * keeps the first function out of coffsplit's offset-0 POOL and makes the
 * body's own `.align 2` pads come out as the target's bytes.  The screen
 * (probes/m25_537ec/v1.c, verify.py) measured 396 B with 0 differing bytes
 * after the fourteen `e8` call rel32s are masked; the plant bites (290).
 *
 * WHAT IT DOES.  Free and clear three scalar pointers (p+0x5c0c, p+0x5c08,
 * p+0x5c80), then walk five counted pointer arrays freeing each non-null
 * element and zeroing it (16 elements at p+0x5c84, 11 at p+0x5c54, 4 at
 * p+0x5c10, 256 at p+0x5808, 11 at p+0x5c20), call g_4b40 on p+4 before the
 * second array, free and clear two more scalars (p+0x5c4c, p+0x5c50) at their
 * target positions, and finally call the three sub-destructors g_5de00 /
 * g_5dab0 / g_5d9b0 on p+0x4e8c (the target materialises that address once in
 * %ebx and reuses it for all three pushes).
 *
 * Removing the g27.c block (object slice 396 B = 0x18C, G27_D5A1.O, the LAST
 * placed G27 slice) shifts only the two UNPLACED later G27 slices
 * (_t_5397c and the 2-B _g27_padend), so no placed layout name or trim moves;
 * the 0x537ec row names this carrier's G7E_0010.O slice (prefix G7E; G7C/G7D
 * are already g27ctor/g27load).
 *
 * READABLE C, NOT recovered original source.
 */
void g27dest_pad0(void)
{
}

__asm__(".balign 16");

extern void g_6679c(void *);
extern void g_4b40(void *);
extern void g_5de00(void *);
extern void g_5dab0(void *);
extern void g_5d9b0(void *);

void t_537ec(char *p)
{
    int i;

    if (*(void **)(p + 0x5c0c)) {
        g_6679c(*(void **)(p + 0x5c0c));
        *(void **)(p + 0x5c0c) = 0;
    }
    if (*(void **)(p + 0x5c08)) {
        g_6679c(*(void **)(p + 0x5c08));
        *(void **)(p + 0x5c08) = 0;
    }
    if (*(void **)(p + 0x5c80)) {
        g_6679c(*(void **)(p + 0x5c80));
        *(void **)(p + 0x5c80) = 0;
    }
    for (i = 0; i <= 0xf; i++) {
        if (((void **)(p + 0x5c84))[i]) {
            g_6679c(((void **)(p + 0x5c84))[i]);
            ((void **)(p + 0x5c84))[i] = 0;
        }
    }
    g_4b40(p + 4);
    for (i = 0; i <= 0xa; i++) {
        if (((void **)(p + 0x5c54))[i]) {
            g_6679c(((void **)(p + 0x5c54))[i]);
            ((void **)(p + 0x5c54))[i] = 0;
        }
    }
    for (i = 0; i <= 3; i++) {
        if (((void **)(p + 0x5c10))[i]) {
            g_6679c(((void **)(p + 0x5c10))[i]);
            ((void **)(p + 0x5c10))[i] = 0;
        }
    }
    for (i = 0; i <= 0xff; i++) {
        if (((void **)(p + 0x5808))[i]) {
            g_6679c(((void **)(p + 0x5808))[i]);
            ((void **)(p + 0x5808))[i] = 0;
        }
    }
    if (*(void **)(p + 0x5c4c)) {
        g_6679c(*(void **)(p + 0x5c4c));
        *(void **)(p + 0x5c4c) = 0;
    }
    for (i = 0; i <= 0xa; i++) {
        if (((void **)(p + 0x5c20))[i]) {
            g_6679c(((void **)(p + 0x5c20))[i]);
            ((void **)(p + 0x5c20))[i] = 0;
        }
    }
    if (*(void **)(p + 0x5c50)) {
        g_6679c(*(void **)(p + 0x5c50));
        *(void **)(p + 0x5c50) = 0;
    }
    g_5de00(p + 0x4e8c);
    g_5dab0(p + 0x4e8c);
    g_5d9b0(p + 0x4e8c);
}
