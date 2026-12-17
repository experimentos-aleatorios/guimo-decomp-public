/* 0x91e4 -- DJGPP protected-mode IRQ 9 (keyboard) ISR installer.
 *
 * Resets the keyboard scan-code tables via g_92d4(self), registers the IRQ 9
 * handler g_9254 in the installed _go32_dpmi_seginfo wrapper (g_85248),
 * allocates its IRET wrapper via g_6809c (_go32_dpmi_allocate_iret_wrapper),
 * records the code selector via _go32_my_cs() (<go32.h> -> <sys/segments.h>),
 * saves the previous protected-mode vector 9 into g_85238 via g_680dc
 * (_go32_dpmi_get_protected_mode_interrupt_vector), installs vector 9 via
 * g_680f0 (_go32_dpmi_set_protected_mode_interrupt_vector), and performs one
 * initial call to g_9254(self).
 *
 * EXTRA_FLAGS:
 */
#include <go32.h>
#include <dpmi.h>

extern void g_92d4(void *self);
extern void g_9254(void *self);

extern int g_6809c(_go32_dpmi_seginfo *info);
extern int g_680dc(int vector, _go32_dpmi_seginfo *info);
extern int g_680f0(int vector, _go32_dpmi_seginfo *info);

extern _go32_dpmi_seginfo g_85238;
extern _go32_dpmi_seginfo g_85248;

void t_91e4(void *self)
{
    g_92d4(self);
    g_85248.pm_offset = (unsigned long)g_9254;
    g_6809c(&g_85248);
    g_85248.pm_selector = _go32_my_cs();
    g_680dc(9, &g_85238);
    g_680f0(9, &g_85248);
    g_9254(self);
}
