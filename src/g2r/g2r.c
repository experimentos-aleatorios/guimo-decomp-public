/* g2r.c -- the "%s.RGB" palette loader, census row 0x38d0 (92 B) plus the
 * 16-byte literal pool the target keeps at 0x38c0 (round s24_rgb, series S).
 *
 * WHY THIS IS ITS OWN TRANSLATION UNIT, measured not assumed: gcc 2.7.2 emits a
 * TU's literal pool at the HEAD of the TU's .text, and the target's two string
 * bytes sit exactly 16 bytes before the function's first instruction:
 *
 *   0x38c0  25 73 2e 52 47 42 00    "%s.RGB\0"
 *   0x38c7  8d 36 ... 8d b4 26 00 00 00    gcc's 16-byte alignment fill
 *   0x38d0  55 89 e5 83 ec 30 ...  the function (census row, 92 B, ends 0x392c)
 *
 * This TU's own object (built from THIS file) is 108 B of .text = those exact
 * 108 bytes: pool at object offset 0, function at 0x10.  So the row is the
 * object, and it is placed at 0x38c0 (see src/g2r/layout.tsv).
 *
 * The body decoded from the target's own bytes:
 *   0x38d9  mov 0x8(%ebp),%edi        s
 *   0x38dc  mov 0xc(%ebp),%eax        arg
 *   0x38df  push eax / push $0x38c0 / lea -0x30(%ebp),%ebx / push ebx
 *   0x38e9  call 0x67bfc              _sprintf(buf48, "%s.RGB", arg)
 *   0x38f5  lea 0x30c(%edi),%esi      &s->pal2
 *   push 0x300 / push 0 / push esi / push ebx / push [edi]
 *   0x3900  call 0x1f60              fio_entry(s->f, buf, s->pal2.p, 0, 0x300)
 *   0x3905  add $0x20,%esp ; cmp $1,%eax ; jne 0x3920
 *   0x390d  push esi / push edi / call 0x3a10   g2_3a10(s, s->pal2.p)
 *   0x3914  mov $1,%eax ; jmp 0x3922 ; nop ; lea 0x0(%esi,%eiz,1),%esi
 *   0x3920  xor eax,eax
 *   0x3922  lea -0x3c(%ebp),%esp ; pop ebx/esi/edi ; mov ebp,esp ; pop ebp ; ret
 *
 * The three load-bearing source facts (each cost a shape in round s24_rgb):
 *  (1) the guard is `== 1`, not `!= 0` -- the target emits `cmp $0x1,%eax`
 *      (2 B of immediate), so the call's int return is compared with 1;
 *  (2) the 0x30-byte name buffer is a real local array (`char name[0x30]`,
 *      `sub esp,0x30`), filled by sprintf, not a pointer or a static buffer;
 *  (3) `s->pal2.p` is read ONCE into a register and reused for the load call and
 *      the apply call; spelling it twice makes gcc re-load it (shape B, 36
 *      differing bytes).
 */

#include <stdio.h>
#include <string.h>

typedef struct G2PAL { unsigned char p[0x300]; } G2PAL;

typedef struct G2 {
    void *v0;      /* 0x000  the FIO handle */
    int   v4;      /* 0x004 */
    char *buf;     /* 0x008  the 0xfa00-byte decoded-image buffer */
    G2PAL pal;     /* 0x00c  768-byte VGA palette */
    G2PAL pal2;    /* 0x30c  its working copy */
} G2;

extern int  fio_entry(void *f, const char *name, void *buf, int off, int size);
extern void g2_3a10(G2 *s, unsigned char *pal);

/* 0x38d0 (92 B, 1 caller): build "<name>.RGB", read 0x300 bytes into the
 * working palette copy, and apply it.  Returns 1 on success, 0 otherwise. */
int g2_38d0(G2 *s, const char *arg)
{
    char name[0x30];

    sprintf(name, "%s.RGB", arg);
    if (fio_entry(s->v0, name, s->pal2.p, 0, 0x300) == 1) {
        g2_3a10(s, s->pal2.p);
        return 1;
    }
    return 0;
}
