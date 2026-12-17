/* MATCHED 2590 B (0x28f40..0x2995e), lawcheck CLEAN */
/* row 0x28f40 (2590 B): const dword table + 20 ctor/registration wrappers.
   0x28f40..0x290c8 = 98 dwords of .text data (vtable-ish tables).
   0x290c8..0x2995e = wrappers: g_9740(self,a1..a5); set vptr; init; return self. */
extern void g_9740(void *, void *, void *, void *, void *, void *);
extern void g_1d3f4(void *);
extern void g_27c38(void *);
extern void g_26cb8(void *);
extern void g_268c8(void *);
extern void g_267a8(void *);
extern void g_25728(void *);
extern void g_25038(void *);
extern void g_24f58(void *);
extern void g_249a8(void *);
extern void g_247f8(void *);
extern void g_23068(void *);
extern void g_22ea8(void *);
extern void g_22cb8(void *);
extern void g_22a68(void *);
extern void g_21998(void *);
extern void g_21628(void *);
extern void g_212e8(void *);
extern void g_20248(void *);
extern void g_20168(void *);
extern void g_1f028(void *);

struct S28f40 {
    char pad_0[0x1bc];
    void *f_1bc;
    char pad_1[0x2a4 - 0x1bc - 4];
    int f_2a4;
};

const unsigned int t_28f40[98] = {
    0x00000000, 0x0001ce74, 0x00000000, 0x0001d668, 0x00000000, 0x0001d828,
    0x00000000, 0x00021a38, 0x00000000, 0x0001ede8, 0x00000000, 0x00000000,
    0x00000000, 0x00021868, 0x00000000, 0x0001ce74, 0x00000000, 0x0001d668,
    0x00000000, 0x0001d828, 0x00000000, 0x0001de88, 0x00000000, 0x0001ede8,
    0x00000000, 0x000216b8, 0x00000000, 0x00000000, 0x00000000, 0x000214f8,
    0x00000000, 0x0001ce74, 0x00000000, 0x0001d668, 0x00000000, 0x0001d828,
    0x00000000, 0x0001de88, 0x00000000, 0x0001ede8, 0x00000000, 0x00021388,
    0x00000000, 0x00000000, 0x00000000, 0x00021298, 0x00000000, 0x0001ce74,
    0x00000000, 0x0001d668, 0x00000000, 0x0001d828, 0x00000000, 0x000202e8,
    0x00000000, 0x0001ede8, 0x00000000, 0x00000000, 0x00000000, 0x000201f8,
    0x00000000, 0x0001ce74, 0x00000000, 0x0001d668, 0x00000000, 0x0001d828,
    0x00000000, 0x0001de88, 0x00000000, 0x0001ede8, 0x00000000, 0x00000000,
    0x00000000, 0x00020008, 0x00000000, 0x0001ce74, 0x00000000, 0x0001d668,
    0x00000000, 0x0001d828, 0x00000000, 0x0001f0b8, 0x00000000, 0x0001ede8,
    0x00000000, 0x00000000, 0x00000000, 0x0001d114, 0x00000000, 0x0001ce74,
    0x00000000, 0x0001d668, 0x00000000, 0x0001d828, 0x00000000, 0x0001de88,
    0x00000000, 0x0001ede8,
};

