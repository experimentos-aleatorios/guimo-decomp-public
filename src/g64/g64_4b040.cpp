/* Readable C++ reconstruction of row 0x4b040 (288-B slice 0x4b040..0x4b160,
 * carrier src/g64/g64.c): World destructor `t_4b040`.
 *
 * Compiled with pinned GCC 2.7.2.1 cc1plus (`extern "C"`) and default `--tu g64`
 * flags (no EXTRA_FLAGS).  Zero volatile, zero inline-asm barriers, zero
 * register pins, zero `_g_0`.
 *
 * `goto dtor_epilogue; dtor_epilogue:` reproduces the C++ destructor cleanup
 * label that flushes deferred stack pops (`add $0x10,%esp`) between the body
 * and the compiler-generated subobject destructor (`g_905c(&w->surface, 2)`)
 * and conditional deleting-destructor free (`if (in_chrg & 1) g_6679c(w)`).
 * Trailing `__asm__(".align 4");` reproduces the 15-B `.align 4` inter-function
 * pad (`jmp +0xd` + 13 `nop` at 0x4b151..0x4b15f).
 */

extern "C" {
extern void g_4a6d0(void *);
extern void g_6679c(void *);
extern void g_5dab0(void *);
extern void g_5d9b0(void *);
extern void g_5de40(void *);
extern void g_5de00(void *);
extern void g_905c(void *, int);
}

struct Row408 {
    void *cells[0x408 / 4];
};

struct World {
    int f0;
    void *f4;                         /* 0x00004 */
    char pad0[0x1dd18 - 0x8];
    Row408 tab_b[6];                  /* 0x1dd18..0x1f548 */
    char pad1[0x1f5f0 - 0x1f548];
    int f1f5f0;                       /* 0x1f5f0 */
    char pad2[0x1f79c - 0x1f5f4];
    void *f1f79c;                     /* 0x1f79c */
    char surface[0x2781c - 0x1f7a0];  /* 0x1f7a0..0x2781c */
};

extern "C" void t_4b040(World *w, int in_chrg)
{
    int i, j;

    w->f1f5f0 = 0;
    g_4a6d0(w);

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 256; j++) {
            if (w->tab_b[i].cells[j] != 0) {
                g_6679c(w->tab_b[i].cells[j]);
                w->tab_b[i].cells[j] = 0;
            }
        }
    }

    if (w->f4 != 0) {
        g_6679c(w->f4);
        w->f4 = 0;
    }

    g_5dab0(w->f1f79c);
    g_5d9b0(w->f1f79c);
    g_5de40(w->f1f79c);
    g_5de00(w->f1f79c);

    goto dtor_epilogue;
dtor_epilogue:
    g_905c(&w->surface, 2);
    if (in_chrg & 1)
        g_6679c(w);
}

__asm__(".align 4");
