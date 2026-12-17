/* Row 0x1d114..0x1d3f4 (736 B = 0x2e0, carrier TU src/g64/g64.c).
 *
 * Base actor tick/update virtual method (vtable slot +0x08/+0x0c in
 * `vtbl_1d5e4`, `src/g30/g30_1d5c4.cpp`).  Dispatches state handlers by
 * `fa4`, updates ground/contact flag `f214` via `g_108d0`, updates health
 * tier `f218` using panic timer `f2a0` and `f48` vs `f30 / 3` and
 * `g_1d104 * f30` (`g_1d104` = 2.0/3.0 in row 0x1d104), checks target lock
 * via `g_150c0`, invokes the five virtual AI/behavior hooks (vtable slots
 * +0x10/+0x14 through +0x30/+0x34), clears `f1c0`, applies accumulated
 * action votes (`f1cc..f1dc`), resets those votes, and finishes with
 * `g_9e60`.
 *
 * Compiled as C++ (`extern "C"` selects pinned cc1plus) under default g64
 * flags (`src/g25/gcc.opt` + B1), no EXTRA_FLAGS, zero asm / zero volatile.
 */
extern "C" {
extern int g_9940(void *);
extern void g_11b60(void *);
extern void g_fb10(void *);
extern void g_12a70(void *);
extern int g_108d0(void *);
extern int g_150c0(void *);
extern void g_a750(void *);
extern int g_a790(void *);
extern void g_15240(void *);
extern void g_9e60(void *);
extern double g_1d104;
}

struct ActorBase {
    char pad0[0x30];
    int f30;
    char pad34[0x14];
    int f48;
    char pad4c[0x58];
    int fa4;
    char pada8[0x4];
    void *fac;
    char padb0[0x10c];

    virtual int v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

struct Actor : ActorBase {
    int f1c0;
    char pad1c4[0x8];
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int f1dc;
    char pad1e0[0x28];
    void *f208;
    char pad20c[0x4];
    int f210;
    int f214;
    int f218;
    char pad21c[0x44];
    int f260;
    char pad264[0x3c];
    int f2a0;
};

extern "C" int t_1d114(Actor *self)
{
    if (!g_9940(self))
        return 0;

    if (self->fa4 == 6)
        return 1;
    if (self->fa4 == 4)
        g_11b60(self);
    if (self->fa4 == 1)
        g_fb10(self);
    if (self->fa4 == 3)
        g_12a70(self);

    if (g_108d0(self) == 1)
        self->f214 = 1;
    if (g_108d0(self) == 0)
        self->f214 = 0;

    if (self->f2a0 > 0) {
        self->f2a0--;
        self->f218 = 2;
    } else if (self->f48 != -1) {
        if (self->f48 <= self->f30 / 3)
            self->f218 = 2;
        else if (!(self->f48 > g_1d104 * self->f30))
            self->f218 = 1;
        else
            self->f218 = 0;
    } else {
        self->f218 = 0;
    }

    int r = g_150c0(self);
    if (r == 1) {
        self->f208 = self->fac;
        self->f210 = 1;
    } else if (r != 0x45) {
        self->f210 = 0;
    }

    self->v1();
    self->v2();
    self->v3();
    self->v4();
    self->v5();
    self->f1c0 = 0;

    if (self->f1d4 > 0 && self->fa4 == 3)
        self->fa4 = 4;
    if (self->f1cc > 0)
        g_a750(self);
    if (self->f1d8 > 0) {
        if (g_a790(self) == 0)
            self->f260 = 1;
        else
            self->f260 = 0;
    } else {
        if (self->fa4 == 2)
            self->fa4 = 1;
        self->f260 = 0;
    }
    if (self->f1dc > 0)
        g_15240(self);
    if (self->f1d0 > 0 && self->fa4 != 3)
        g_12a70(self);

    self->f1cc = 0;
    self->f1d0 = 0;
    self->f1d4 = 0;
    self->f1d8 = 0;
    self->f1dc = 0;
    g_9e60(self);
    return 1;
}
