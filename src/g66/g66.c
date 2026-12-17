/* DJGPP 2.01 (Oct 5 1996) libc __setmode() -- row 0x6ebfc (220 B, G66.O).
 * Closes OPEN(S49-Q1): matches the Oct 5 1996 djdev201 ~setmode.c body
 * (prior to the Oct 31 __libc_read_termios_hook guard).
 */
#include <dpmi.h>
#include <errno.h>
#include <fcntl.h>

extern int __doserr_to_errno(int doserr);
extern int __djgpp_set_ctrl_c(int enable);
extern char *__file_handle_modes;
extern void __file_handle_set(int fd, int mode);

int __setmode(int handle, int mode)
{
    __dpmi_regs regs;
    int oldmode, newmode;

    regs.x.ax = 0x4400;
    regs.x.bx = handle;
    regs.x.dx = 0;
    __dpmi_int(0x21, &regs);
    if (regs.x.flags & 1) {
        errno = __doserr_to_errno(regs.x.ax);
        return -1;
    }
    oldmode = newmode = regs.x.dx;

    if (mode & O_BINARY)
        newmode |= 0x20;
    else
        newmode &= ~0x20;

    if ((oldmode & 0x80) && (oldmode & 0x03) && handle == 0)
        __djgpp_set_ctrl_c(!(mode & O_BINARY));
    else if (oldmode & 0x80) {
        regs.x.ax = 0x4401;
        regs.x.bx = handle;
        regs.x.dx = newmode & 0xff;
        __dpmi_int(0x21, &regs);
        if (regs.x.flags & 1) {
            errno = __doserr_to_errno(regs.x.ax);
            return -1;
        }
        if (handle == 0)
            __djgpp_set_ctrl_c(!(mode & O_BINARY));
    }

    oldmode = __file_handle_modes[handle];
    newmode = (oldmode & ~(O_BINARY | O_TEXT)) | (mode & (O_BINARY | O_TEXT));
    __file_handle_set(handle, newmode);
    oldmode &= (O_BINARY | O_TEXT);

    return oldmode;
}
