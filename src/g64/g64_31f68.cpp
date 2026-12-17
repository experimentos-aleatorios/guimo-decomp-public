/* Reconstruction of the 0x31f68 row.
 *
 * The carrier TU is C++: an inline member keeps the message literal in
 * .text (this COFF chain has no .rodata), placing LC0 at the start of
 * the row and the entry at +0x10.  The original call uses the absolute
 * address of that literal, so the object has no .text relocation for it.
 */

struct g_target {
    char before20[0x20];
    int state20;
    char beforea4[0xa4 - 0x24];
    int modea4;
    char before174[0x174 - 0xa8];
    int limit174;
};

struct g_owner {
    char before14[0x14];
    void *dest14;
    char before30[0x30 - 0x18];
    int ticks30;
    char before48[0x48 - 0x34];
    int ticks48;
    char before5c[0x5c - 0x4c];
    int *value5c;
    char beforea4[0xa4 - 0x60];
    int modea4;
    char beforeac[0xac - 0xa8];
    struct g_target *target;
};

extern "C" {
    int g_98c0(void *, int);
    void g_165f0(void *, int);
    void g_4be20(void *, int);
}

/* Inline C++ member: keeps this TU in cc1plus mode and emits the
   string literal into .text ahead of the entry. */
struct g_updater {
    static const char *message() { return "Stone surfing!"; }
};

extern "C" void t_31f68(struct g_owner *owner)
{
    if (owner->target->state20 != 0)
        return;
    if (owner->target->modea4 != 4)
        return;
    if (g_98c0(owner->target, 0xb) != 1)
        return;

    g_165f0(owner, *owner->value5c);

    owner->modea4 = 4;
    owner->ticks48 = 0x127;
    owner->ticks30 = 0x127;
    owner->target->limit174 = 0xc8;

    g_4be20(owner->dest14, 0x31f68);
}

__asm__(".align 4");
