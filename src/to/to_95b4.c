/* Reconstruction of the 0x95b4 row.  The entry is a frameless cdecl helper
   that clears one struct field, passes the struct pointer plus four field
   addresses to a callback, then copies two fields into two other fields.
   The trailing bytes are the compiler's section-alignment NOPs for the next
   function (two `lea 0(%esi),%esi` encodings); one alignment directive emits
   them so the 64-byte slice is complete. */
struct s_95b4 {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    int f1c;
};

extern void g_95f4(struct s_95b4 *p, int *a, int *b, int *c, int *d);

void t_95b4(struct s_95b4 *p)
{
    p->f1c = 0;
    g_95f4(p, &p->f04, &p->f08, &p->f14, &p->f18);
    p->f0c = p->f04;
    p->f10 = p->f08;
}

/* Layout pad: alignment NOPs of the following function. */
__asm__(".align 4");
