/* g6.c -- round s38_small: the SMALL-ROW sweep, batch 1 (non-frame-pointer
 * family: `-fomit-frame-pointer` from B1.OPT, no `push %ebp` in any target
 * row here).
 *
 * Every offset below is a MEASURED displacement read out of the target's own
 * bytes with probes/s38_small/rowscan.py --at <addr> (tools/gd/coffimg.py +
 * objdump, never a hand parse).
 *
 *   row     size  what the bytes are
 *   0x5f910  11 B a `.data` global cleared to 0
 *   0x6609c  67 B an aligned-allocation wrapper over _malloc (0x6a4fc)
 *   0x6666c  99 B a two-array reset over the counters at 0x85abc/0x85ac4
 *   0xa6e0  104 B a four-guard state setter (struct fields only)
 *   0x2c254  99 B a per-frame counter step with a two-exit return
 */

#include <pc.h>            /* inportb/outportb: the target's inline `in`/`out` */

/* The .data globals are stated as ABSOLUTE symbols in src/link/djgpp.djl
 * (`_g_<addr> = 0x<addr>`), the s21_bss device: the name already carries the
 * target address, so no storage is allocated and a reference resolves to it. */
extern int g_85460;             /* 0x85460 */
extern int *g_85abc;            /* 0x85abc, a POINTER (the target indexes it) */
extern int *g_85ac4;            /* 0x85ac4, a POINTER */
extern int g_85ac0;             /* 0x85ac0 */
extern int g_85ac8;             /* 0x85ac8 */
extern int g_85acc;             /* 0x85acc */
extern int g_85ad0;             /* 0x85ad0 */
extern int g_85ad4;             /* 0x85ad4 */

/* _malloc, 0x6a4fc (CENSUS_symbols_derived.tsv:749).  Stated as an ABSOLUTE
 * symbol in src/link/djgpp.djl, NOT as a call to `malloc`: measured, the link
 * map of the s37 image carries NO malloc.o ("grep -c malloc.o MAP.TXT" -> 0),
 * so an unresolved reference would make ld PULL that archive member and append
 * its ~1 KB of .text AFTER the placed block -- adding differing bytes instead of
 * fixing four.  The absolute symbol makes the call displacement carry the
 * target's own value and pulls nothing. */
void *g_6a4fc(unsigned int n);

/* A one-byte anchor so the FIRST graded row does not sit at object offset 0:
 * coffsplit's planner treats offset 0 as a head pad and the first function is
 * swallowed by the pool slice (measured again THIS round: with no anchor,
 * G6.SPLIT reads `G6POOL src 0..0x280` and carries no `_g6_5f910` slice at all,
 * so the row could never be placed).  Same device, same reason, as
 * `g2b_pad0`/`g4_pad0`.  NOT placed; claims no target byte. */
void g6_pad0(void)
{
}

/* 0x5f910 (11 B): c7 05 60 54 08 00 00 00 00 00 c3
 *   movl $0,0x85460 ; ret */
void g6_5f910(void)
{
    g_85460 = 0;
}

/* 0x6609c (67 B):
 *   8b 44 24 04             mov 0x4(%esp),%eax      n
 *   85 c0                   test %eax,%eax
 *   7f 08                   jg  +8                  (if (n <= 0) return 0)
 *   31 c0 c3                xor %eax,%eax ; ret
 *   83 c0 04 50             add $4,%eax ; push %eax
 *   e8 ..                   call _malloc (0x6a4fc)
 *   89 c1 83 c4 04          mov %eax,%ecx ; add $4,%esp
 *   85 c9 74 1e             test %ecx,%ecx ; je fail
 *   88 c8 24 03             mov %cl,%al ; and $3,%al
 *   b2 04 28 c2             mov $4,%dl ; sub %al,%dl
 *   0f b6 c2 01 c1          movzbl %dl,%eax ; add %eax,%ecx
 *   88 51 ff                mov %dl,-0x1(%ecx)      the pad count goes BEFORE p
 *   89 c8 c3                mov %ecx,%eax ; ret
 * The padding is 4 - (p & 3), so a 4-byte-aligned block gets a 4-byte pad and
 * the returned pointer is aligned. */
void *g6_6609c(int n)
{
    unsigned char *p;
    unsigned char pad;

    if (n <= 0)
        return 0;
    p = (unsigned char *)g_6a4fc((unsigned int)n + 4);
    if (!p)
        return 0;
    pad = 4 - ((unsigned char)p & 3);
    p += pad;
    p[-1] = pad;
    return p;
}

/* 0x6666c (99 B): two parallel arrays reset to zero, then the head of the
 * first one is seeded from two scalars.
 *   0f eb                   ebx = g_85ad4 (count)
 *   39 d8 7d 22             cmp %eax,%ebx ; jge end     (entry test)
 *   8b 35 bc 5a 08 00       esi = g_85abc   (12-byte records)
 *   8b 0d c4 5a 08 00       ecx = g_85ac4   (8-byte records)
 *   31 d2                   edx = 0
 *   c7 41 04 00..           [ecx+4] = 0
 *   c7 84 16 04 00..        [esi+edx+4] = 0
 *   83 c1 08  81 c2 0c 00.. ecx += 8 ; edx += 0xc
 *   40  39 d8 7c e5         eax++ ; cmp %eax,%ebx ; jl loop
 *   8b 05 c4 5a 08 00       eax = g_85ac4
 *   8b 15 cc 5a 08 00       edx = g_85acc
 *   89 10                   [eax] = edx
 *   8b 15 d0 5a 08 00       edx = g_85ad0
 *   89 50 04                [eax+4] = edx
 *   c7 05 c8 5a 08 00 01..  g_85ac8 = 1
 *   c7 05 c0 5a 08 00 00..  g_85ac0 = 0
 * The two `add` widths (8 and 0xc) are the two array element sizes. */
struct E8 {
    int a, b;
};
struct E12 {
    int x, y, z;
};

void g6_6666c(void)
{
    struct E8 *a = (struct E8 *)g_85ac4;
    struct E12 *b = (struct E12 *)g_85abc;
    int i;

    for (i = 0; i < g_85ad4; i++) {
        a->b = 0;
        b[i].y = 0;
        a++;
    }
    a = (struct E8 *)g_85ac4;
    a->a = g_85acc;
    a->b = g_85ad0;
    g_85ac8 = 1;
    g_85ac0 = 0;
}

/* 0xa6e0 (104 B): four guards, three stores, one byte read out of a table.
 *   8b 4c 24 0c             ecx = arg1                       s
 *   8b 5c 24 10             ebx = arg2                       v
 *   83 b9 04 01 00 00 01    cmp $1,0x104(%ecx) ; je end
 *   8b 41 60                eax = s->[0x60]                  base
 *   8b b0 00 04 00 00       esi = [eax+0x400]                an int
 *   d1 fe                   sar $1,%esi
 *   83 b9 8c 00 00 00 00    cmp $0,0x8c(%ecx) ; jne end
 *   89 99 88 00 00 00       s->[0x88] = v
 *   c7 41 7c 00..           s->[0x7c] = 0
 *   c7 81 84 00 00 00 01    s->[0x84] = 1
 *   8b 51 60                edx = s->[0x60]
 *   8d 04 5b                eax = v*3
 *   03 b4 82 84 03 00 00    esi += [edx+eax*4+0x384]         an int table
 *   89 f0  8a 84 10 90 01.. al = [eax+edx+0x190]             a byte table
 *   88 41 80                s->[0x80] = al
 *   c7 81 8c 00 00 00 01    s->[0x8c] = 1 */
typedef struct {
    char pad0[0x60];
    char *f60;                  /* 0x60 */
    char pad1[0x7c - 0x64];
    int f7c;                    /* 0x7c */
    unsigned char f80;          /* 0x80 */
    char pad2[0x84 - 0x81];
    int f84;                    /* 0x84 */
    int f88;                    /* 0x88 */
    int f8c;                    /* 0x8c */
    char pad3[0x104 - 0x90];
    int f104;                   /* 0x104 */
} SA;

void g6_a6e0(SA *s, int v)
{
    char *base;
    int t;

    if (s->f104 == 1)
        return;
    base = s->f60;
    t = *(int *)(base + 0x400) >> 1;
    if (s->f8c != 0)
        return;
    s->f88 = v;
    s->f7c = 0;
    s->f84 = 1;
    t += ((int *)(base + 0x384))[v * 3];
    s->f80 = *(unsigned char *)(base + 0x190 + t);
    s->f8c = 1;
}

/* 0x2c254 (99 B): a per-frame step.
 *   8b 54 24 04             edx = arg1                        s
 *   83 ba c0 01 00 00 00    cmp $0,0x1c0(%edx)
 *   75 15                   jne else            -> s->[0x1c0] = 0
 *   8b 82 a4 00 00 00       eax = s->[0xa4]
 *   89 42 64                s->[0x64] = eax      (the if-arm)
 *   eb 0a / nops            jmp join
 *   c7 82 c0 01 00 00 00..  s->[0x1c0] = 0          (the else-arm)
 *   join:
 *   0f b7 42 3a             eax = (unsigned short)s->[0x3a]
 *   01 42 44                s->[0x44] += eax
 *   66 8b 4a 3a             cx = s->[0x3a]
 *   66 39 4a 3c             cmp cx,s->[0x3c] ; jbe skip     (if f3c > cx)
 *   0f b6 42 3e             eax = (unsigned char)s->[0x3e]
 *   01 c1                   cx += ax
 *   66 89 4a 3a             s->[0x3a] = cx
 *   skip:
 *   83 7a 70 01             cmp $1,s->[0x70] ; je ret0
 *   b8 01 00 00 00 c3       mov $1,%eax ; ret
 *   31 c0 c3                xor %eax,%eax ; ret */
typedef struct {
    char pad0[0x3a];
    unsigned short f3a;
    unsigned short f3c;
    unsigned char f3e;
    char pad1[0x44 - 0x3f];
    int f44;
    char pad2[0x64 - 0x48];
    int f64;
    char pad3[0x70 - 0x68];
    int f70;
    char pad4[0xa4 - 0x74];
    int fa4;
    char pad5[0x1c0 - 0xa8];
    int f1c0;
} SC;

int g6_2c254(SC *s)
{
    if (s->f1c0 == 0) {
        s->f64 = s->fa4;
    } else {
        s->f1c0 = 0;
    }
    s->f44 += (unsigned short)s->f3a;
    if (s->f3c > s->f3a) {
        s->f3a += (unsigned char)s->f3e;
    }
    switch (s->f70) {
    case 1:
        return 0;
    }
    return 1;
}

/* ---- batch 1b: two more rows of the same global cluster ------------------ */

extern int g_859dc;             /* 0x859dc, a BYTE guard */
extern int g_859e0;             /* 0x859e0, a count */
extern int g_859ec[];           /* 0x859ec, a 12-byte-record array */

/* 0x666dc (119 B), no frame pointer (ebp is a general register here):
 *   55 57 56 53             push ebp ; push edi ; push esi ; push ebx
 *   8b 15 d4 5a 08 00       edx = g_85ad4
 *   39 15 c0 5a 08 00       cmp %edx,g_85ac0
 *   7c 0e                   jl  body        (else return 0)
 *   31 c0 5b 5e 5f 5d c3    xor %eax,%eax ; pops ; ret
 *   body:
 *   8b 1d c8 5a 08 00       ebx = g_85ac8      the budget
 *   be ff ff ff ff          esi = -1           best index
 *   31 c0 31 c9             eax = 0 (best) ; ecx = 0 (i)
 *   39 d0 7d 26             cmp %edx,%eax ; jge done
 *   8b 2d c4 5a 08 00       ebp = g_85ac4
 *   89 d7                   edi = n
 *   loop:
 *   85 db 7c 18             if (ebx <= 0) goto done
 *   8b 54 cd 04             edx = [ebp+ecx*8+4]
 *   85 d2 7c 09             if (edx <= 0) goto next
 *   4b                      ebx--
 *   39 c2 7c 04             if (edx <= eax) goto next
 *   89 ce 89 d0             esi = ecx ; eax = edx
 *   next: 41 39 f9 7c e7     ecx++ ; cmp %edi,%ecx ; jl loop
 *   done:
 *   85 f6 7c 16             if (esi < 0) goto ret0
 *   83 c0 fc                eax -= 4
 *   pops ; ret
 *   ret0: xor %eax,%eax ; pops ; ret
 * The `-4` on the winning value and the `-1` sentinel are both the target's. */
int g6_666dc(void)
{
    int n = g_85ad4;
    int left;
    int i;
    int best = 0;
    int besti = -1;

    if (g_85ac0 >= n)
        return 0;
    left = g_85ac8;
    for (i = 0; i < n; i++) {
        int v;

        if (left <= 0)
            break;
        v = g_85ac4[i * 2 + 1];
        if (v <= 0)
            continue;
        left--;
        if (v > best) {
            besti = i;
            best = v;
        }
    }
    if (besti < 0)
        return 0;
    return best - 4;
}

/* 0x65648 (134 B), no frame pointer:
 *   57 56 53                push edi ; push esi ; push ebx
 *   8b 7c 24 10             edi = arg1
 *   8b 74 24 14             esi = arg2
 *   80 3d dc 59 08 00 00    if (g_859dc == 0) return -1
 *   a1 e0 59 08 00          eax = g_859e0
 *   83 f8 07 7e 44          if (eax <= 7) goto search ; else return -1
 *   search:
 *   31 c9                   ecx = 0                   (the record index)
 *   bb ec 59 08 00          ebx = 0x859ec             (the array)
 *   31 d2                   edx = 0                   (its byte offset)
 *   loop:
 *   8b 44 13 04             eax = [ebx+edx+4]
 *   85 c0 7c ..             if (eax < 0) goto found
 *   83 c2 0c 41 83 f9 07 7e .. edx += 0xc ; ecx++ ; if (ecx <= 7) goto loop
 *   return -1
 *   found:
 *   89 ba ec 59 08 00       [edx+0x859ec] = edi     (record +0)
 *   89 74 13 04             [ebx+edx+4] = esi       (record +4)
 *   89 74 13 08             [ebx+edx+8] = esi       (record +8)
 *   a1 e0 59 08 00 40       eax = g_859e0 ; eax++ ; g_859e0 = eax
 *   a1 e0 59 08 00          eax = g_859e0            (a DEAD reload: kept)
 *   89 c8                   eax = ecx                (the return value)
 * The first field is arg1, the second and third are arg2. */
int g6_65648(int a, int b)
{
    int i;
    int *r = g_859ec;

    if (g_859dc == 0)
        return -1;
    if (g_859e0 > 7)
        return -1;
    for (i = 0; i < 8; i++) {
        if (r[i * 3 + 1] < 0) {
            r[i * 3] = a;
            r[i * 3 + 1] = b;
            r[i * 3 + 2] = b;
            g_859e0++;
            return i;
        }
    }
    return -1;
}

/* 0x9564 (68 B), no frame pointer:
 *   53                      push ebx
 *   31 db                   ebx = 0            (the timeout counter)
 *   b1 03                   cl = 3             (the mask, kept in cl)
 *   ba 01 02 00 00          edx = 0x201        (SImode port: pc.h's form)
 *   b0 ff   ee              al = 0xff ; out %al,(%dx)
 *   top: 81 fb 5f ea 00 00  cmp $0xea5f,%ebx ; jg ret0
 *   ba 01 02 00 00          edx = 0x201
 *   ec                      in (%dx),%al
 *   84 c1                   test %al,%cl
 *   74 0e                   je  hit
 *   43  eb e9               ebx++ ; jmp top
 *   hit: 81 fb 5f ea 00 00  cmp $0xea5f,%ebx ; jg ret0   <- the RE-CHECK
 *   b8 01 00 00 00          eax = 1
 *   5b c3                   pop ; ret
 *   ret0: 31 c0 5b c3       xor %eax,%eax ; pop ; ret
 * A bounded wait on port 0x201 for the low TWO bits to clear; 0xea5f is the
 * iteration bound and the success path re-tests it before returning 1. */
int g6_9564(void)
{
    int i;
    unsigned char m = 3;

    outportb(0x201, 0xff);
    for (i = 0; i <= 0xea5f && (inportb(0x201) & m); i++)
        ;
    if (i > 0xea5f)
        return 0;
    return 1;
}
