/* 0x9364 -- DOS INT 33h mouse-position query.
 * Two DJGPP union REGS layouts (36 bytes each) sit in the frame;
 * eax=3 selects "get cursor position and button status".
 */
typedef struct {
    unsigned int edi;
    unsigned int esi;
    unsigned int ebp;
    unsigned int cflag;
    unsigned int ebx;
    unsigned int edx;
    unsigned int ecx;
    unsigned int eax;
    unsigned short eflags;
} Regs;

extern void g_67858(int intno, Regs *inregs, Regs *outregs);

void t_9364(void *unused, unsigned short *buttons,
            unsigned short *row, unsigned short *col)
{
    Regs inregs, outregs;
    unsigned int status, y, x;

    inregs.eax = 3;
    g_67858(0x33, &inregs, &outregs);

    /* The button status survives in a register; the other two fields are
       round-tripped through scratch temporaries and reloaded for output. */
    status = outregs.ecx;
    outregs.ecx = status;
    y = outregs.edx;
    outregs.edx = y;
    x = outregs.ebx;
    outregs.ebx = x;

    *buttons = (unsigned short)status;
    *row = (unsigned short)outregs.edx;
    *col = (unsigned short)outregs.ebx;
}
