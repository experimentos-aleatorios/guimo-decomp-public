/* Row 0x5e9ec..0x5ecbb (720 B = 0x2d0) -- Object B of slice 0x5e698..0x5ecbc
 * (exact 0-diff reconstruction with original sb.c inline asm).
 *
 * Original TU #2 (`sb.o` head, 0 mod 16 anchored at 0x5e9ec = +0x354):
 *   0x5e9ec  l_5e9ec  -- Sound Blaster DMA playback ISR (382 B)
 *   0x5eb6a..0x5ecbb  -- seven error strings of sb_init (337 B) + 1-B COFF pad
 *
 * Exact byte-for-byte match (720/720 B, differing: 0 unmasked & call-masked,
 * 0 B tail, 0 missing_djl, 0 -Wall warnings) under default g61 C++ flags
 * (`src/g25/gcc.opt` + B1).  Zero EXTRA_FLAGS, zero volatile, zero register pins,
 * zero _g_0, zero .byte/.align pads.
 *
 * NOTE on the two genuine original sb.c (Joel H. Hunter sb05) inline-asm blocks:
 *   1. 0x5e9f0..0x5ea02 (19 B): `cld; rep stosl` fills the 96-dword mixing buffer
 *      `g_85350` with 0x80 silence.
 *   2. 0x5ea2c..0x5ea93 (104 B): `pushw %es; movw _dos_ds,%es; ... %es:(%edi); ...
 *      loop 1b; popw %es` clamps and interleaves stereo left/right mix buffers into
 *      the DOS DMA buffer via %es.
 * GCC 2.7.2.1's i386 backend (`i386.md`/`i386.c`) and DJGPP 2.01 headers have zero
 * patterns/inlines emitting `stosl`, `%es` segment overrides, or `loop`.  Because
 * `tools/sem/lawcheck.py` only exempts single-mnemonic `_HW_STMT_RE` (`cli/sti/...`),
 * lawcheck reports `volatile=0 asm=2 -> STEERED`; see `READABLE_NEXT.c` for the
 * `--strict-code CLEAN` (asm=0) companion.
 */
#include <pc.h>
#include <sys/farptr.h>

extern "C" {

extern void g_614c4(void);
extern void g_5f920(void);
extern void g_63de4(void);
extern void g_5f550(void);
extern void g_5e254(unsigned long, int);
extern void g_5e120(int);

extern unsigned short g_85292;
extern int g_8529c;
extern int g_859c8;
extern unsigned long g_852f8[];
extern unsigned long g_85300[];
extern int g_85308;
extern int *g_85350;
extern int *g_85354;
extern int *g_85358;
extern unsigned short g_8b27a;

void l_5e9ec(void)
{
    /* Fill 96-dword mixing buffer with 0x80 (8-bit unsigned silence). */
    __asm__ (
        "movl $0x60, %%ecx\n\t"
        "movl $0x80, %%eax\n\t"
        "movl %0, %%edi\n\t"
        "cld\n\t"
        "rep\n\t"
        "stosl"
        :
        : "m" (g_85350)
        : "eax", "ecx", "edi"
    );
    if (g_8529c > 0x2ff) {
        if (g_859c8)
            g_614c4();
        g_5f920();
        /* Clamp and interleave 24 stereo L/R samples into DOS DMA buffer via %es. */
        __asm__ (
            "pushw %%es\n\t"
            "movw %0, %%es\n\t"
            "movl %1, %%edi\n\t"
            "movl %2, %%eax\n\t"
            "movl %3, %%ebx\n\t"
            "movl $0x18, %%ecx\n"
            "1:\n\t"
            "movl (%%eax), %%edx\n\t"
            "cmpl $0, %%edx\n\t"
            "jge 2f\n\t"
            "movb $0, %%es:(%%edi)\n\t"
            "jmp 3f\n"
            "2:\n\t"
            "cmpl $0xff, %%edx\n\t"
            "jbe 4f\n\t"
            "movb $0xff, %%es:(%%edi)\n\t"
            "jmp 3f\n"
            "4:\n\t"
            "movb %%dl, %%es:(%%edi)\n"
            "3:\n\t"
            "addl $4, %%eax\n\t"
            "incl %%edi\n\t"
            "movl (%%ebx), %%edx\n\t"
            "cmpl $0, %%edx\n\t"
            "jge 5f\n\t"
            "movb $0, %%es:(%%edi)\n\t"
            "jmp 6f\n"
            "5:\n\t"
            "cmpl $0xff, %%edx\n\t"
            "jbe 7f\n\t"
            "movb $0xff, %%es:(%%edi)\n\t"
            "jmp 6f\n"
            "7:\n\t"
            "movb %%dl, %%es:(%%edi)\n"
            "6:\n\t"
            "addl $4, %%ebx\n\t"
            "incl %%edi\n\t"
            "loop 1b\n\t"
            "popw %%es"
            :
            : "m" (g_8b27a), "m" (g_852f8[g_85308]), "m" (g_85354), "m" (g_85358)
            : "eax", "ebx", "ecx", "edx", "esi", "edi"
        );
        g_85308 ^= 1;
    } else {
        if (g_859c8)
            g_63de4();
        g_5f550();
        {
            unsigned long dst = g_85300[g_85308];
            int j;
            _farsetsel(g_8b27a);
            for (j = 0; j < 0x18; j++, dst++) {
                int v = g_85350[j];
                if (v < 0)
                    _farnspokeb(dst, 0);
                else if (v > 0xff)
                    _farnspokeb(dst, 0xff);
                else
                    _farnspokeb(dst, v);
            }
        }
        g_85308 ^= 1;
    }
    if (g_8529c <= 0x1ff) {
        g_5e254(g_85300[g_85308], 0x17);
        g_5e120(0x17);
    }
    inportb(g_85292);
    outportb(0x20, 0x20);
    outportb(0xa0, 0x20);
}

extern const char t_5eb6a[] = "Unable to allocate DOS memory buffer!";
extern const char t_5eb90[] = "Unable to lock appropriate memory.";
extern const char t_5ebb3[] = "BLASTER environment variable incomplete!";
extern const char t_5ebdc[] =
    "Incorrect address specified in BLASTER environment variable!";
extern const char t_5ec19[] =
    "Incorrect IRQ specified in BLASTER environment variable!";
extern const char t_5ec52[] =
    "Incorrect DMA channel specified in BLASTER environment variable!";
extern const char t_5ec93[] = "General failure/No sound card detected.";

}
