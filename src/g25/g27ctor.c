/* g27ctor.c -- M5 round m14_ctor516: a CARRIER TU for ONE recovered function,
 * the constructor at 0x5160c (228 B).
 *
 * WHY IT IS ITS OWN TU (measured this round).  The C body is 228 B when the
 * function starts at an object offset 0 mod 4; the loop pads gcc emits under
 * `-malign-loops=2` are computed from the OBJECT offset, not the vaddr.  Inside
 * src/g25/g27.c the same function landed at object offset 0xB792 (2 mod 4),
 * because that TU's .text base is 2 mod 4 relative to 0x5160c, and gcc then
 * inserted 2 extra pad bytes (the slice measured 230 B, the next row's symbol
 * moved from 0xB876 to 0xB878).  A carrier TU places the function at 0x10.
 *
 * The `pad0` + `.balign 16` are the m06 law: coffsplit's offset-0 POOL eats a
 * TU's first function, and the alignment is relative to the object, so the
 * function must start at an object offset that is 0 mod 16 (here 0x10) for the
 * body's own pads to come out the target's bytes.
 */
void g27ctor_pad0(void)
{
}

__asm__(".balign 16");

/* ---- 0x5160c / 228 B: a constructor ---------------------------------------
 * Four &p->field calls, five scalar zero stores, five countdown zero loops,
 * then return p.  The empty `do {} while (0);` is load-bearing for EMISSION
 * ORDER only: it flushes gcc's deferred caller-pop so `add $0x10,%esp` lands
 * before the stores, as the target does.  The four calls are real relocations
 * to the link script's absolute `_g_<hex>` symbols.
 */
typedef struct { char pad[1]; } T_5160c;

extern void g_3450(void *);
extern void g_1550(void *);
extern void g_9144(void *);
extern void g_5d830(void *);

T_5160c *t_5160c(T_5160c *p)
{
    int i;

    g_3450((char *)p + 0x4);
    g_1550((char *)p + 0x624);
    g_9144((char *)p + 0x4e6c);
    g_5d830((char *)p + 0x4e8c);
    do { } while (0);
    *(int *)((char *)p + 0x5c80) = 0;
    *(int *)((char *)p + 0x5c4c) = 0;
    *(int *)((char *)p + 0x5c50) = 0;
    *(int *)((char *)p + 0x5c08) = 0;
    *(int *)((char *)p + 0x5c0c) = 0;
    for (i = 3; i >= 0; i--)
        ((int *)((char *)p + 0x5c10))[i] = 0;
    for (i = 0xa; i >= 0; i--)
        ((int *)((char *)p + 0x5c20))[i] = 0;
    *(int *)((char *)p + 0x7cb8) = 0;
    for (i = 0xff; i >= 0; i--)
        ((int *)((char *)p + 0x5808))[i] = 0;
    for (i = 0xa; i >= 0; i--)
        ((int *)((char *)p + 0x5c54))[i] = 0;
    for (i = 0xf; i >= 0; i--)
        ((int *)((char *)p + 0x5c84))[i] = 0;
    *(int *)((char *)p + 0x7b7c) = 0;
    return p;
}
