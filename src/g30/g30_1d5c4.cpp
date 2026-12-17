/* Object A of row 0x1d5c4: 0x1d5c4..0x1d667 (164 B = 0xa4).
 * Tail of original object starting at 4-mod-16:
 *   0x1d5c4..0x1d5e0  t_1d5c4     base destructor (vptr -> 0x1d5e4, call g_1add0)
 *   0x1d5e4..0x1d61b  vtbl_1d5e4  56-B C++ vtable (7 entries)
 *   0x1d624..0x1d665  ctor_1d624  base constructor (call g_9740, vptr -> 0x1d5e4, call g_1d3f4)
 *   0x1d666..0x1d667  2-B COFF .text pad (`8d 36`)
 */
extern "C" {
extern void g_1add0(void *, int);
extern void g_9740(void *, void *, void *, void *, void *, void *);
extern void g_1d3f4(void *);
extern void g_1d114(void);
extern void g_1ce74(void);
extern void g_1ccf4(void);
extern void g_1cd04(void);
extern void g_1cd14(void);
extern void g_1cd24(void);

extern void * const vtbl_1d5e4[14];

void t_1d5c4(char *self, int flags)
{
    *(const void * const **)(self + 0x1bc) = (const void * const *)vtbl_1d5e4;
    g_1add0(self, flags);
}
}

void * const vtbl_1d5e4[14] = {
    0, 0,
    0, (void *)&g_1d114,
    0, (void *)&g_1ce74,
    0, (void *)&g_1ccf4,
    0, (void *)&g_1cd04,
    0, (void *)&g_1cd14,
    0, (void *)&g_1cd24,
};

extern "C" void *ctor_1d624(void *o, void *a, void *b, void *c, void *d, void *e)
{
    g_9740(o, a, b, c, d, e);
    *(const void * const **)((char *)o + 0x1bc) = (const void * const *)vtbl_1d5e4;
    if (0) goto l1;
l1:
    g_1d3f4(o);
    if (0) goto l2;
l2:
    return o;
}
