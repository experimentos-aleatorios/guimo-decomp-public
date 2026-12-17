/* g27load.c -- M5 round m18_4b3c0: a CARRIER TU for ONE recovered function,
 * the .DNA loader at 0x4b3c0 (204 B).
 *
 * WHY ITS OWN TU.  The g27.c block _t_4b3c0 transcribed the target's 204 B
 * including the compiler's own loop-alignment pads (a 1-byte nop + a 4-byte
 * lea before the first loop, two 7-byte leas before the second).  Inside
 * g27.c those pads would be recomputed from the OBJECT offset: the block
 * starts at object 0x736C (0xC mod 16), not the target vaddr 0x4b3c0 (0 mod
 * 16), so gcc's `.align` padding would land differently.  A carrier TU places
 * the function at object offset 0x10 (0 mod 16) via the m06 law: an empty
 * pad0 + `.balign 16` keeps the first function out of coffsplit's offset-0
 * POOL and makes the body's own pads come out the target's bytes.  The
 * screen (probes/m18_4b3c0/v6.c, verify.py) measured 204 B with 0 differing
 * bytes after the three `e8` call rel32s are masked; the plant bites.
 *
 * WHAT IT DOES.  Allocate the 0x23c80-byte record block at p->[4] if absent
 * (g_667b0 = operator new[]/malloc); seed the 0x30-byte file-name buffer with
 * the "GUIMO.DNA" literal at 0x4b3b0 (g_4b3b0, an absolute .text datum); read
 * one block through g_2cc0 (fio2's "read one block", 0 on failure).  On
 * success count the records (stride 0x394, 0x9f+1 of them) whose first int is
 * not -1 into p->[8]; on failure set every record's first int to -1 and zero
 * p->[8].  Return 1 on success, 0 otherwise.
 *
 * The success loop keeps a local `data = p->[4]` (the target loads it once
 * before the loop), while the failure loop re-reads p->[4] inside the loop
 * (the target reloads `mov 0x4(%esi),%eax` at the top of every iteration) --
 * that is what keeps the failure loop from being turned into a countdown by
 * the pinned cc1.  The `i = 0;` statement before `data = ...` is load-bearing
 * for EMISSION ORDER only: it makes the target's `xor %edx,%edx` precede the
 * `mov 0x4(%esi),%ecx`.
 *
 * Removing the g27.c block (object slice 204 B = 0xCC) shifts the later G27
 * slice names by -0xCC; probes/m18_4b3c0/layout_m18.tsv and trim_m18.tsv carry
 * that shift, and the 0x4b3c0 row names this carrier's G7D_0010.O slice
 * (prefix G27L would make `G27L_0010` 10 chars, over the DOS 8.3 limit, so
 * the split prefix is G7D).
 */
void g27load_pad0(void)
{
}

__asm__(".balign 16");

extern void *g_667b0(int);
extern int g_67bfc(char *, const char *, ...);
extern int g_2cc0(void *, char *, void *, long, long);
extern char g_4b3b0[];

int t_4b3c0(char *p)
{
    char buf[0x30];
    char *data;
    int i;

    if (*(void **)(p + 4) == 0) {
        void *t = g_667b0(0x23c80);
        *(void **)(p + 4) = t;
        if (t == 0)
            return 0;
    }
    g_67bfc(buf, g_4b3b0);
    if (g_2cc0(*(void **)(p + 0x1f794), buf, *(void **)(p + 4), 0, 0x23c80) == 1) {
        *(int *)(p + 8) = 0;
        i = 0;
        data = *(char **)(p + 4);
        for (; i <= 0x9f; i++)
            if (*(int *)(data + i * 0x394) != -1)
                (*(int *)(p + 8))++;
        return 1;
    }
    for (i = 0; i <= 0x9f; i++)
        *(int *)((char *)(*(void **)(p + 4)) + i * 0x394) = -1;
    *(int *)(p + 8) = 0;
    return 0;
}
