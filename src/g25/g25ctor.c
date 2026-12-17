/* g25ctor.c -- M5 round m17_5fbc: a CARRIER TU for ONE recovered function,
 * the destructor at 0x5fbc (276 B).
 *
 * WHY ITS OWN TU.  The target keeps a FRAME POINTER (`push %ebp; mov %esp,%ebp`,
 * epilogue rebuilds esp from ebp); gcc emits that only under
 * -fno-omit-frame-pointer (src/g25/flags_min.opt), and g25.c itself must stay
 * frameless (the m01_first recovered 0x9ec0 body there is frameless, and the
 * flag would re-code it).  The function starts at object offset 0x10 via the
 * m06 carrier law (pad0 + .balign 16; coffsplit's offset-0 POOL eats the pad).
 *
 * WHAT IT DOES.  Free p->[0x62c] if set; then free every element of five
 * counted pointer arrays (counts at 0x7c50 / 0x7cb8 / 0x7d00 / 0x7bec /
 * 0x7d40, elements one word after each count except the 0x7c50 pair, whose
 * array starts at 0x7c54); finally zero the five counts, in the target's order.
 * The 276 B body screens byte-identical modulo the six `call _g_6679c` rel32s
 * (probes/m17_5fbc/verify.py, plant bites).
 *
 * Removing the g25.c block (source object slice 276 B = 0x114) shifts the
 * later G25 slice names by -0x114; probes/m17_5fbc/layout_m17.tsv and
 * trim_m17.tsv carry that shift, and the 0x5fbc row names this carrier's
 * GM2_0010.O slice (prefix G25C is 9 chars with `_0010`, over the DOS 8.3
 * limit, so the split prefix is GM2).
 */
void g25ctor_pad0(void)
{
}

__asm__(".balign 16");

extern void g_6679c(void *);

void t_5fbc(char *p)
{
    int i;

    if (*(void **)(p + 0x62c)) {
        g_6679c(*(void **)(p + 0x62c));
        *(void **)(p + 0x62c) = 0;
    }
    for (i = 0; i < *(int *)(p + 0x7c50); i++)
        g_6679c(((void **)(p + 0x7c54))[i]);
    for (i = 0; i < *(int *)(p + 0x7cb8); i++)
        g_6679c(((void **)(p + 0x7cc0))[i]);
    for (i = 0; i < *(int *)(p + 0x7d00); i++)
        g_6679c(((void **)(p + 0x7d08))[i]);
    for (i = 0; i < *(int *)(p + 0x7bec); i++)
        g_6679c(((void **)(p + 0x7bf0))[i]);
    for (i = 0; i < *(int *)(p + 0x7d40); i++)
        g_6679c(((void **)(p + 0x7d48))[i]);
    *(int *)(p + 0x7d40) = 0;
    *(int *)(p + 0x7bec) = 0;
    *(int *)(p + 0x7d00) = 0;
    *(int *)(p + 0x7cb8) = 0;
    *(int *)(p + 0x7c50) = 0;
}
