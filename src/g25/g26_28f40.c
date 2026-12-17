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

void *l_290c8(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_290c8_a:
    g_1d3f4(self);
l_290c8_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28c58;
    g_27c38(self);
l_290c8_c:
    return self;
}

void *l_29138(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29138_a:
    g_1d3f4(self);
l_29138_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28c90;
    g_26cb8(self);
l_29138_c:
    return self;
}

void *l_291a8(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_291a8_a:
    g_1d3f4(self);
l_291a8_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28cc8;
    g_268c8(self);
l_291a8_c:
    return self;
}

void *l_29218(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29218_a:
    g_1d3f4(self);
l_29218_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28d00;
    g_267a8(self);
l_29218_c:
    return self;
}

void *l_29288(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29288_a:
    g_1d3f4(self);
l_29288_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28d38;
    g_25728(self);
l_29288_c:
    return self;
}

void *l_292f8(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_292f8_a:
    g_1d3f4(self);
l_292f8_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28d70;
    g_25038(self);
l_292f8_c:
    return self;
}

void *l_29368(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29368_a:
    g_1d3f4(self);
l_29368_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28da8;
    g_24f58(self);
l_29368_c:
    return self;
}

void *l_293d8(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_293d8_a:
    g_1d3f4(self);
l_293d8_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28de0;
    g_249a8(self);
l_293d8_c:
    return self;
}

void *l_29448(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29448_a:
    g_1d3f4(self);
l_29448_b:
    s->f_1bc = (void *)0x28e18;
    g_247f8(self);
l_29448_c:
    return self;
}

void *l_294a8(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_294a8_a:
    g_1d3f4(self);
l_294a8_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28e50;
    g_23068(self);
l_294a8_c:
    return self;
}

void *l_29518(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29518_a:
    g_1d3f4(self);
l_29518_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28e88;
    g_22ea8(self);
l_29518_c:
    return self;
}

void *l_29588(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29588_a:
    g_1d3f4(self);
l_29588_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28ec0;
    g_22cb8(self);
l_29588_c:
    return self;
}

void *l_295f8(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_295f8_a:
    g_1d3f4(self);
l_295f8_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28ef8;
    g_22a68(self);
l_295f8_c:
    return self;
}

void *l_29668(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29668_a:
    g_1d3f4(self);
l_29668_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28f30;
    g_21998(self);
l_29668_c:
    return self;
}

void *l_296d8(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_296d8_a:
    g_1d3f4(self);
l_296d8_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28f68;
    g_21628(self);
l_296d8_c:
    return self;
}

void *l_29748(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29748_a:
    g_1d3f4(self);
l_29748_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28fa8;
    g_212e8(self);
l_29748_c:
    return self;
}

void *l_297b8(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_297b8_a:
    g_1d3f4(self);
l_297b8_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x28fe8;
    g_20248(self);
l_297b8_c:
    return self;
}

void *l_29828(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29828_a:
    g_1d3f4(self);
l_29828_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x29020;
    g_20168(self);
l_29828_c:
    return self;
}

void *l_29898(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29898_a:
    g_1d3f4(self);
l_29898_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
    s->f_1bc = (void *)0x29058;
    g_1f028(self);
l_29898_c:
    return self;
}

void *l_29908(void *self, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct S28f40 *s = self;

    g_9740(self, a1, a2, a3, a4, a5);
    s->f_1bc = (void *)0x1d5e4;
l_29908_a:
    g_1d3f4(self);
l_29908_b:
    s->f_1bc = (void *)0x29090;
    s->f_2a4 = 0;
l_29908_c:
    return self;
}
