/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Row 0x5d6c..0x5e0c (160 B, src/g64/g64.c carrier) -- `.MAA` animation table
 * loader (`t_5d6c`, 0x5d6c..0x5df8) plus trailing in-.text format string
 * `"%s.MIN"` (0x5df9..0x5dff) for the next function and 12-B `.align 4` pad
 * (0x5e00..0x5e0b).
 */

extern "C" {

extern int g_67bfc(char *buf, const char *fmt, ...);
extern int g_1f60(void *fh, const char *name, void *dst, int mode, int size);

struct MaaEntry {
    char pad00[0x40];
    int active;                     /* +0x40 */
    int param;                      /* +0x44 */
};

struct G64 {
    void *fh;                       /* +0x0000 */
    char pad0004[0x3ebc - 4];       /* +0x0004 */
    MaaEntry maa[200];              /* +0x3ebc (200 * 0x48 = 0x3840) */
    short state[200];               /* +0x76fc (200 * 2 = 0x190) */
    int param[200];                 /* +0x788c (200 * 4 = 0x320) */
    int count;                      /* +0x7bac */
};

int t_5d6c(G64 *p, const char *name)
{
    char fname[48];
    int i;

    g_67bfc(fname, (const char *)0x5d5a, name);
    if (!g_1f60(p->fh, fname, p->maa, 0, -1))
        return -6;

    for (i = 0; i < 200; i++) {
        if (p->maa[i].active == 0)
            break;
        p->param[i] = p->maa[i].param;
        p->state[i] = 0;
        p->count = i + 1;
    }

    return 1;
}

extern const char tail_5df9[] = "%s.MIN";
__asm__(".align 4");

}
