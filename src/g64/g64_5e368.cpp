/* EXTRA_FLAGS: -fvolatile-global */
/* Row 0x5e368..0x5e688 (800 B = 0x320) -- Sound Blaster IRQ auto-detection
 * (original `detect.o` head, paired with `src/g61/g61_5e698.cpp`).
 *
 * Locks the IRQ-detect handler code range (`g_5e9e8..g_5e928`) and shared
 * state (`g_86c18` detected IRQ number, `g_85278` DMA override flag) via DPMI,
 * saves protected-mode vectors for IRQs 2/3/5/7/10 (`0x0a/0x0b/0x0d/0x0f/0x72`),
 * allocates IRET wrappers around `g_5e9c8/g_5e9a8/g_5e988/g_5e968/g_5e938`,
 * unmasks those IRQs on the master/slave 8259 PICs (`0x21`/`0xa1`), triggers a
 * DSP test interrupt (`0xf2` via `g_5de70`), spins until an ISR sets `g_86c18`,
 * restores PIC masks and old vectors, frees the IRET wrappers, and returns
 * `g_86c18`.
 *
 * Compiled as C++ (`extern "C"`) under default g64 flags (`src/g25/gcc.opt` + B1)
 * plus `-fvolatile-global` (established in `src/g25/g28_65bf0.c`) so the
 * ISR-written global `g_86c18` is reloaded in the spin loop and copied via
 * `%ecx` on return without requiring a `volatile` keyword in source.
 */
#include <pc.h>
#include <dpmi.h>
#include <sys/segments.h>

extern "C" {

extern int g_86c18;
extern int g_85278;

extern void g_5e928(void);
extern void g_5e938(void);
extern void g_5e968(void);
extern void g_5e988(void);
extern void g_5e9a8(void);
extern void g_5e9c8(void);
extern void g_5e9e8(void);

extern int g_67c94(void *, unsigned long);
extern int g_67c3c(void *, unsigned long);
extern int g_6a354(int, __dpmi_paddr *);
extern int g_6a380(int, __dpmi_paddr *);
extern int g_6809c(_go32_dpmi_seginfo *);
extern int g_680b0(_go32_dpmi_seginfo *);
extern void g_5de70(int);

int t_5e368(void)
{
    _go32_dpmi_seginfo wrap2, wrap3, wrap5, wrap7, wrap10;
    __dpmi_paddr old2, old3, old5, old7, old10;
    __dpmi_paddr new2, new3, new5, new7, new10;
    unsigned char pic1, pic2;

    g_86c18 = 0;

    if (g_67c94((void *)g_5e9e8, (unsigned long)g_5e928 - (unsigned long)g_5e9e8) != 0)
        goto fail;
    if (g_67c3c(&g_86c18, sizeof(g_86c18)) != 0)
        goto fail;
    if (g_67c3c(&g_85278, sizeof(g_85278)) == 0)
        goto locked;
fail:
    return 0;

locked:
    g_6a354(0x0a, &old2);
    g_6a354(0x0b, &old3);
    g_6a354(0x0d, &old5);
    g_6a354(0x0f, &old7);
    g_6a354(0x72, &old10);

    wrap2.pm_offset = (unsigned long)g_5e9c8;
    wrap2.pm_selector = _my_cs();
    wrap3.pm_offset = (unsigned long)g_5e9a8;
    wrap3.pm_selector = _my_cs();
    wrap5.pm_offset = (unsigned long)g_5e988;
    wrap5.pm_selector = _my_cs();
    wrap7.pm_offset = (unsigned long)g_5e968;
    wrap7.pm_selector = _my_cs();
    wrap10.pm_offset = (unsigned long)g_5e938;
    wrap10.pm_selector = _my_cs();

    g_6809c(&wrap2);
    g_6809c(&wrap3);
    g_6809c(&wrap5);
    g_6809c(&wrap7);
    g_6809c(&wrap10);

    new2.offset32 = wrap2.pm_offset;
    new2.selector = wrap2.pm_selector;
    new3.offset32 = wrap3.pm_offset;
    new3.selector = wrap3.pm_selector;
    new5.offset32 = wrap5.pm_offset;
    new5.selector = wrap5.pm_selector;
    new7.offset32 = wrap7.pm_offset;
    new7.selector = wrap7.pm_selector;
    new10.offset32 = wrap10.pm_offset;
    new10.selector = wrap10.pm_selector;

    pic1 = inportb(0x21);
    pic2 = inportb(0xa1);
    outportb(0x21, pic1 & 0x53);
    outportb(0xa1, pic2 & 0xfb);

    g_6a380(0x0a, &new2);
    g_6a380(0x0b, &new3);
    g_6a380(0x0d, &new5);
    g_6a380(0x0f, &new7);
    g_6a380(0x72, &new10);

    g_5de70(0xf2);

    while (!g_86c18);

    outportb(0x21, pic1);
    outportb(0xa1, pic2);

    g_6a380(0x0a, &old2);
    g_6a380(0x0b, &old3);
    g_6a380(0x0d, &old5);
    g_6a380(0x0f, &old7);
    g_6a380(0x72, &old10);

    g_680b0(&wrap2);
    g_680b0(&wrap3);
    g_680b0(&wrap5);
    g_680b0(&wrap7);
    g_680b0(&wrap10);

    return g_86c18;
}

}
