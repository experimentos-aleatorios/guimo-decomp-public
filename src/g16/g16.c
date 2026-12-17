/* g16.c -- round s54_band: the 0x9xxx MOUSE/KEYBOARD band of the game region,
 * chosen by MEASUREMENT (probes/s54_band/pool.py: 306 unplaced rows / 339,891 B;
 * this is the contiguous, integer-only, unwritten cluster inside it).
 *
 *  0x9324   54 B  INT 0x33 AX=0, the mouse RESET: AX comes back 0 when no
 *                 driver is installed.  Body first written by lane TIER
 *                 (src/tier/tier_z.c) and never PLACED, which is why the
 *                 ledger still read it unplaced.
 *  0x9254  128 B  the IRQ-9 handler: read port 0x60, treat 0xE0/0xDF (the
 *                 `(unsigned char)(c + 0x20) <= 1` test) as a prefix, else
 *                 latch a make/break bit into one of three tables selected by
 *                 the 0x85234 "extended" flag, then EOI port 0x20.
 *  0x91e4   78 B  the ISR install: allocate_iret_wrapper, get/set PM vector 9,
 *                 ending with one direct call of the handler.
 *  0x9144  158 B  the joystick install: two DPMI locks, lock_code over the ISR
 *                 span 0x9254..0x92d4, the 256-B clear, the iret-wrapper
 *                 install, then `strcasecmp(argv[i], "-nojoystick")`.
 *
 * The image is STRIPPED: every name below is OURS.  Evidence is the byte
 * compare; every .data/.text operand is an ABSOLUTE symbol in src/link/djgpp.djl
 * so the instruction carries a REAL DIR32 relocation and the gate resolves it,
 * instead of a pinned literal that would fake the bytes.
 *
 * SCREENING LAW (measured this round, probes/s54_band/screen.py): the host gas
 * reads `.align N` as N BYTES where the PINNED DOS gas 2.7 reads it as 2^N, so
 * the screen rewrites every `.align` to `.p2align` before assembling; without
 * that, every pad is 1..3 B short and every displacement after it is wrong.
 */
#include <dos.h>
#include <string.h>

extern char g_850b4[];   /* 0x850b4  120-B zero run: break table (extended) */
extern char g_85134[];   /* 0x85134  256-B zero run: make table            */
extern char g_851b4[];   /* 0x851b4   29-B zero run: make table (extended) */
extern char g_85233[];   /* 0x85233  the 256-B clear's high byte           */
extern char g_85234[];   /* 0x85234  1-B flag: last scan code was extended */
extern char g_85238[];   /* 0x85238  8-B seginfo: the SAVED vector 9       */
extern char g_85248[];   /* 0x85248  8-B seginfo: the INSTALLED wrapper    */
extern char g_8524c[];   /* 0x8524c  its 32-bit handler address            */
extern char g_85250[];   /* 0x85250  its 16-bit code segment              */
extern char g_732a4[];   /* 0x732a4  the program's argv                    */
extern char g_732a8[];   /* 0x732a8  the program's argc                    */

extern void t_92d4(void *unused);
extern void t_9254(void *unused);

/* The DPMI host calls.  MEASURED this round: `__go32_dpmi_allocate_iret_wrapper`
 * and `__go32_dpmi_get_protected_mode_interrupt_vector` are UNDEFINED at the
 * link ("G16_00D0.O(.text+0x1b): undefined reference to ...") because the
 * project's link does not pull their archive members -- so they are reached by
 * the ABSOLUTE-symbol device (src/link/djgpp.djl `_g_6809c`/`_g_680dc`/`_g_680f0`,
 * the same one s38 used for malloc), which is exactly how the target's own
 * `call` reaches them.  The two `__go32_dpmi_lock_*` calls DO resolve. */
extern int __go32_dpmi_lock_data(void *addr, unsigned long size);
extern int __go32_dpmi_lock_code(void *addr, unsigned long size);
extern int g_6809c(void *info);
extern int g_680dc(int vec, void *info);
extern int g_680f0(int vec, void *info);

/* NOT GRADED: the offset-0 anchor.  coffsplit's offset-0 POOL slice eats the
 * TU's first function (s33/s38/s43 law), so a zero-length function sits here to
 * give t_9324 a slice of its own. */
void g16_pad0(void)
{
}

/* 0x9324 / 54 B -- INT 0x33 AX=0.  Frame 0x48 = two 36-B `union REGS`; the
 * test is on ZERO (je is taken when AX==0), so the fall-through returns 1. */
int t_9324(void)
{
    union REGS in, out;

    in.x.ax = 0;
    int86(0x33, &in, &out);
    if (out.x.ax == 0)
        return 0;
    return 1;
}

/* 0x9254 / 128 B -- IRQ 9.  `in (%dx),%al` with edx=0x60 and the tail
 * `mov $0x20,%al; out %al,(%dx)` are the two port accesses.  The scan code is
 * kept TWICE (the target does `mov %al,%cl` and then `add $0x20,%al`), and the
 * kept copy lives in %ecx -- pinned here, because gcc's own allocator picks
 * %bl for it and then saves %ebx, which the target does not do (measured:
 * 119 B with a 4-byte frame and a push, vs the target's 128 B with none). */
void t_9254(void *unused)
{
    unsigned char c, k;

    __asm__ __volatile__("inb %%dx, %b0\n\tmovb %b0, %b1"
                         : "=a"(c), "=c"(k) : "d"(0x60));
    if ((unsigned char)(c + 0x20) > 1) {
        if (g_85234[0] == 1) {
            if ((signed char)k < 0)
                g_850b4[k] = 0;
            else
                g_85134[k] = 1;
        } else {
            if ((signed char)k < 0)
                g_85134[k] = 0;
            else
                g_851b4[k] = 1;
            g_85234[0] = 1;
        }
    } else {
        g_85234[0] = 0;
    }
    {
        unsigned char e = 0x20;
        __asm__ __volatile__("outb %b1, %%dx" : : "d"(0x20), "a"(e));
    }
}

/* 0x91e4 / 78 B -- install PM vector 9 on the iret wrapper at 0x85248.  The
 * 32-bit store at 0x8524c is a REAL relocation to the handler's own symbol
 * (`movl $0x9254,0x8524c`), so the handler is NAMED, not pinned. */
void t_91e4(void *status)
{
    unsigned short cs;

    __asm__ __volatile__("" : : "b"(status));   /* the target keeps it in %ebx */
    t_92d4(status);
    *(void **)g_8524c = (void *)&t_9254;
    g_6809c(g_85248);
    __asm__ __volatile__("movw %%cs, %0" : "=a"(cs) : : "memory", "esp");
    *(unsigned short *)g_85250 = cs;
    g_680dc(9, g_85238);
    g_680f0(9, g_85248);
    t_9254(status);
}

/* 0x9144 / 158 B -- lock the handler's data and code, install it, then scan the
 * program's own argv for "-nojoystick" (the literal lives in .text at 0x9134,
 * INSIDE the preceding row, so it is a cast address). */
void *t_9144(int *status)
{
    int i;

    __go32_dpmi_lock_data(g_85134, 0x100);
    __go32_dpmi_lock_data(g_85234, 1);
    __go32_dpmi_lock_code((void *)&t_9254, 0x92d4 - 0x9254);
    t_92d4(status);
    g_85234[0] = 0;
    t_91e4(status);
    *status = 1;
    for (i = 1; i < *(int *)g_732a8; i++) {
        if (!strcasecmp(((char **)*(void **)g_732a4)[i], (char *)0x9134)) {
            *status = 0;
            break;
        }
    }
    return status;
}
