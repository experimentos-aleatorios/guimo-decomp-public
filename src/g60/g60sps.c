/* g60sps.c -- M5 round m38_46490: a CARRIER TU for ONE recovered function,
 * the 576-B .SPS/.SPB level-object loader at 0x46490, followed by the 80-B
 * data tail (a 49-B string pool, a 3-B pad, a 24-B in-row jump table and a
 * 4-B pad) that the g60.c block had transcribed as instructions.
 *
 * WHY ITS OWN TU.  The g60.c block sat at object offset 0xD65 (5 mod 16)
 * while the target function 0x46490 is 0 mod 16 and the function's own
 * alignment fills are function-relative multiples of 0x10 / 4:
 *   +0x7C a 4-B `lea 0x0(%esi,%eiz,1),%esi` before +0x80 (post-load join),
 *   +0x145 11 B (`lea 0x0(%esi,%eiz,1),%esi` + `lea 0x0(%esi),%esi`) before
 *          +0x150 (the WAV-scan arm),
 *   +0x12A a 2-B `lea (%esi),%esi` before +0x12C (early-zero loop),
 *   +0x166 a 2-B `lea (%esi),%esi` before +0x168 (WAV-scan loop).
 * Inside g60.c a C body would take its `.align` from section offset 0xD65 and
 * re-pad at the wrong places.  The m06 carrier law fixes it: an empty pad0 +
 * `.balign 16` puts the function at object 0x10 (0 mod 16).  The target is
 * FRAMELESS (`sub $0x34,%esp; push %ebp/%edi/%esi/%ebx`), so this carrier uses
 * the TU's own chain (gcc.opt + flags_sem.opt: -O3, no frame pointer,
 * -malign-functions=0), the same chain g25disp.c uses.
 *
 * WHAT IT DOES (read off the target's own bytes 0x46490..0x466d0):
 * build "DATA\" + p[0x14 + n*0x30] (the 0x30-byte name-table record) + ".SPS"
 * in a 48-B stack buffer and load it with g_1f60(p->[0x1f794], buf,
 * p+0x31c8+n*0x408, 0, 0x408); return 0 unless that returns 1.  Zero the
 * 0x190-byte record header (100 dwords: p+0x31c8+n*0x408 .. p+0x3554+n*0x408,
 * the target walks a pointer p..p+0x18c with that constant offset).  Then the
 * same "DATA\"+name+".SPB" through the 3-argument g_1ac0, storing the handle at
 * record+0x400 (p+0x35c8+n*0x408); return 0 on a zero handle.  When
 * p->[0x1f5e8]->0xc == 0 && p->[0x1f630] != 0, zero the 16-dword table at
 * p+0x1744+n*0x40 (walking DOWN from +0x1780) and return 1.  Otherwise scan 16
 * "%s%s%02d.WAV" names (0x4647d) with g_67bfc, test each with g_2870, register
 * it with g_5db00 and store the 1-based id (counter+1 then counter++) or 0;
 * when g_85130 == 1 entries 4..15 are skipped (one 12-term `||` chain the
 * pinned cc1 folds to six 2-wide ranges).
 *
 * THREE MEASURED SOURCE DEVICES (each reproduces ONE target window that ~50
 * naive shapes got wrong; probes/m38_46490/report.txt sections 2-3):
 *   (a) the +0x400 store.  The target's SIB is `0x35c8(%esi,%edi,1)` (base esi
 *       = n*0x408, index edi = p).  Written with the multiplication inline the
 *       pinned cc1 puts the scaled term first (base edi).  Forcing the scaled
 *       value through a statement expression -- `({ int v = n * 0x408; v; })`
 *       -- makes it an RTL register, so the plus keeps (p, nterm) and the SIB
 *       prints the target's order; it costs NO instructions (the value is CSE'd
 *       with the one the g_1ac0 argument already computed).
 *   (b) the 16-dword early-zero loop walks DOWN from p+0x1780+n*0x40 with a
 *       countdown `dec %ebx; jns` and a single address register.  The load
 *       expression `p + 0x1780 + n*0x40` is written with the n*0x40 part in a
 *       local (`m`) so the shift is emitted BEFORE the counter init and the
 *       `lea 0x1780(%edi,%eax,1),%eax` AFTER it (the target's order); the loop
 *       itself is a pointer-decrement `for (i = 15, q = ...; i >= 0; i--, q--)`.
 *   (c) the WAV-scan preheader spills `&buf` to 0x10(%esp) BEFORE the table
 *       `lea 0x1744(%edi,%eax,1),%esi`.  Taking the buffer through a local
 *       `char *b` assigned in the for-init between the n*0x40 local and the
 *       table pointer is what puts the spill first (gcc hoists the invariant
 *       where the init expression order says).
 *
 * THE ROW IS CODE + DATA.  The 656-B row is 576 B of code and 80 B of data:
 * a 49-B string pool ("jackfont\0vitality\0friends\0mapoint\0numbers\
 * weapon\0"), a 3-B `lea 0x0(%esi),%esi` pad, a 24-B jump table of six in-row
 * absolute addresses (0x466d0/0x466d9/0x466e2/0x466ea/0x466f2/0x466fa) and a
 * 4-B `lea 0x0(%esi,%eiz,1),%esi` pad.  Here the data is emitted as
 * `.ascii`/`.long` in a separate file-scope asm construct (census class
 * `data`, not code); the six addresses are literal `.long` values so there is
 * no historical DIR8 tail reloc to reproduce.
 *
 * READABLE C, NOT recovered original source: the field offsets, the 48-B
 * buffer, the absolute string addresses and the three devices above are
 * byte-forced transcription.
 */
void g60sps_pad0(void)
{
}

__asm__(".balign 16");

extern char *g_6810c(char *, char *);
extern int g_1f60(void *, char *, void *, int, int);
extern int g_1ac0(void *, char *, void *);
extern int g_67bfc(char *, char *, char *, char *, int);
extern int g_2870(void *, char *);
extern int g_5db00(int, int, char *);
extern int g_85130;

int t_46490(char *p, int n_)
{
    int n = n_;
    char buf[48];
    int i;
    int *q;
    int *e;
    int r;
    int m;
    char *b;
    int off;

    *(int *)buf = *(int *)0x4646d;
    *(short *)(buf + 4) = *(short *)0x46471;
    g_6810c(buf, p + 0x14 + n * 0x30);
    g_6810c(buf, (char *)0x46473);
    if (g_1f60(*(void **)(p + 0x1f794), buf, p + 0x31c8 + n * 0x408, 0, 0x408) != 1)
        return 0;
    off = 0x31c8 + n * 0x408;
    q = (int *)p;
    do {
        *(int *)((char *)q + off) = 0;
        q++;
    } while ((int)q <= (int)(p + 0x18c));

    *(int *)buf = *(int *)0x4646d;
    *(short *)(buf + 4) = *(short *)0x46471;
    g_6810c(buf, p + 0x14 + n * 0x30);
    g_6810c(buf, (char *)0x46478);
    r = g_1ac0(*(void **)(p + 0x1f794), buf, p + 0x31c8 + n * 0x408);
    if (r == 0)
        return 0;
    *(int *)((char *)p + ({ int v = n * 0x408; v; }) + 0x35c8) = r;

    if (*(int *)(*(int *)(p + 0x1f5e8) + 0xc) == 0 && *(int *)(p + 0x1f630) != 0) {
        {
            int m2 = n * 0x40;
            for (i = 15, q = (int *)(p + 0x1780 + m2); i >= 0; i--, q--)
                *q = 0;
        }
        return 1;
    }

    for (i = 0, m = n * 0x40, b = buf, e = (int *)(p + 0x1744 + m); i < 16; e++, i++) {
        if (g_85130 == 1 && (i == 4 || i == 5 || i == 6 || i == 7 || i == 8 || i == 9
            || i == 10 || i == 11 || i == 12 || i == 13 || i == 14 || i == 15)) {
            *e = 0;
        } else {
            g_67bfc(b, (char *)0x4647d, (char *)0x4646d, p + 0x14 + n * 0x30, i);
            if (g_2870(*(void **)(p + 0x1f794), b) <= 0) {
                *e = 0;
            } else if (g_5db00(*(int *)(p + 0x1f79c), *(int *)(p + 0x31c4), b) == 1) {
                *e = *(int *)(p + 0x31c4) + 1;
                ++*(int *)(p + 0x31c4);
            } else {
                *e = 0;
            }
        }
    }
    return 1;
}

/* the row's 80-B data tail, 0x466d0..0x46720, byte for byte */
__asm__(
"	.ascii \"jackfont\\000vitality\\000friends\\000mapoint\\000numbers\\000weapon\\000\"\n"
"	.byte 0x8d, 0x76, 0x00\n"
"	.long 0x466d0\n"
"	.long 0x466d9\n"
"	.long 0x466e2\n"
"	.long 0x466ea\n"
"	.long 0x466f2\n"
"	.long 0x466fa\n"
"	.byte 0x8d, 0x74, 0x26, 0x00\n"
);
