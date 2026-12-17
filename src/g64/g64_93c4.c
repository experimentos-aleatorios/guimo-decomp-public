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
extern void g_9474(void *a, unsigned int x, unsigned int y);

void t_93c4(void *a, unsigned short x1, unsigned short y1,
            unsigned short x2, unsigned short y2)
{
    Regs inregs, outregs;

    inregs.eax = 8;
    inregs.edx = y1;
    inregs.ecx = y2;
    g_67858(0x33, &inregs, &outregs);

    inregs.eax = 7;
    inregs.edx = x1;
    inregs.ecx = x2;
    g_67858(0x33, &inregs, &outregs);

    g_9474(a, ((unsigned int)x1 + (unsigned int)x2) >> 1,
              ((unsigned int)y1 + (unsigned int)y2) >> 1);
}

__asm__(".align 4");
