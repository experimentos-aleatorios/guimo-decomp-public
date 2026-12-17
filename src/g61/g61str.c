/* g61str.c -- M5 round m36_46970: a CARRIER TU for ONE recovered function,
 * the 105-B check-and-load body at 0x46970, followed by the 311-B string/float
 * pool that the g61.c block had transcribed as instructions.
 *
 * WHY ITS OWN TU.  The g61.c block sat at object offset 0x1E91 (1 mod 16)
 * while the target row 0x46970 is 0 mod 16 and the function's own jump target
 * is the 16-aligned 0x469a0 (a 7-byte `lea 0x0(%esi,%eiz,1),%esi` fill).  The
 * m06 carrier law fixes it: an empty pad0 + `.balign 16` puts the function at
 * object 0x10 (0 mod 16).  The target is FRAMELESS (`sub $0x30,%esp; push
 * %esi; push %ebx`), so the TU's own flags (src/g25/gcc.opt + B1.OPT, no
 * flags_sem) are what apply -- the same chain g61blit.c uses.
 *
 * WHAT IT DOES (read off the target's own bytes 0x46970..0x469d9):
 * p->[0x1f5e8] is a pointer; if its +8 int is zero and p->[0x1f630] is not
 * zero the function returns 1 (already loaded).  Otherwise it copies
 * p+0x1f600 into a 48-B stack buffer with g_67484, appends the ".MOD" string at
 * 0x4695e with g_6810c, and returns 1 only if g_5d950(p->[0x1f79c], buf)
 * returns 1 (0 otherwise).
 *
 * THE ROW IS CODE + DATA.  The 416-B row is 105 B of code and 311 B of
 * NUL-terminated strings plus a trailing float (0x3a83126f = 0.001f); the
 * original block transcribed that data as instructions (dec/inc/push lines and
 * three DIR8 relocations to the absolute _g_12/_g_83/_g_3a symbols).  Here the
 * data is emitted as `.ascii`/`.long` in a separate file-scope asm construct
 * (census class `data`, not `code`), so the tail bytes are the same but the
 * source no longer pretends they are instructions.  The screen compared all
 * 416 B with only the three call rel32s masked (probes/m36_46970/verify.py).
 *
 * READABLE C, NOT recovered original source: the field offsets, the 48-B
 * buffer and the 0x4695e string address are byte-forced transcription.
 */
void g61str_pad0(void)
{
}

__asm__(".balign 16");

extern void g_67484(char *, char *);
extern void g_6810c(char *, char *);
extern int g_5d950(int, char *);

int t_46970(char *p)
{
    char buf[48];

    if (*(int *)(*(int *)(p + 0x1f5e8) + 8) == 0 && *(int *)(p + 0x1f630) != 0)
        return 1;
    g_67484(buf, p + 0x1f600);
    g_6810c(buf, (char *)0x4695e);
    if (g_5d950(*(int *)(p + 0x1f79c), buf) != 1)
        return 0;
    return 1;
}

/* the row's 311-B data tail, 0x469d9..0x46b10, byte for byte */
__asm__(
"	.ascii \"JBCKFA\\000\"\n"
"	.ascii \"ARMAGEFUNK\\000\"\n"
"	.ascii \"GUIMONSTER\\000\"\n"
"	.ascii \"FLASH\\000\"\n"
"	.ascii \"SETUP\\000\"\n"
"	.ascii \"Hit the Switches!\\000\"\n"
"	.ascii \"SURFACE\\000\"\n"
"	.ascii \"SURFACE\\134\\000\"\n"
"	.ascii \"Deekore Ruins\\000\"\n"
"	.ascii \"FOREST\\000\"\n"
"	.ascii \"FOREST\\134\\000\"\n"
"	.ascii \"Forest Village\\000\"\n"
"	.ascii \"FALLS\\000\"\n"
"	.ascii \"FALLS\\134\\000\"\n"
"	.ascii \"Orongo Falls\\000\"\n"
"	.ascii \"CASTLE\\000\"\n"
"	.ascii \"CASTLE\\134\\000\"\n"
"	.ascii \"Ghost Castle\\000\"\n"
"	.ascii \"SHIP\\000\"\n"
"	.ascii \"SHIP\\134\\000\"\n"
"	.ascii \"Star Gate\\000\"\n"
"	.ascii \"DATA\\134DISK\\000\"\n"
"	.ascii \"Continue? (Yes/No)\\000\"\n"
"	.ascii \"Exit? (Y/N)\\000\"\n"
"	.ascii \"[Medium detail]\\000\"\n"
"	.ascii \"[Low detail]\\000\"\n"
"	.ascii \"[High detail]\\000\"\n"
"	.ascii \"NECTERION!\\000\"\n"
"	.ascii \"Level Completed!\\000\"\n"
"	.long 0x3a83126f\n"
);
