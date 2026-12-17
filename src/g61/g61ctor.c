/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* cand_r2.c -- readable reconstruction of row 0x905c (232-byte function slice).
 *
 * The C body mirrors the carrier's cleanup/teardown routine: free a set of
 * owned resources, run two destructors, conditionally drop another pointer,
 * reset a counter and hand the two arguments to the last helper.
 *
 * The trailing message is an in-.text string used by the surrounding
 * translation unit; the pinned COFF toolchain emits string constants into
 * .text, so reproducing it here keeps the section layout identical.
 */
extern "C" {

extern void g_6679c(void *p);
extern void g_5fbc(void *p);
extern void g_4b40(void *p);
extern void g_4b70(void *p, void *arg);

struct g_state {
    char pad0[8];          /* 0x000 */
    void *first;           /* 0x008 */
    char pad1[0x600];      /* 0x00c */
    int counter;           /* 0x60c */
    char pad2[0x14];       /* 0x610 */
    void *one_more;        /* 0x624 */
    char pad3[0xc];        /* 0x628 */
    void *slots[10];       /* 0x634 */
    char pad4[0x3858];     /* 0x65c */
    void *far_pointer;     /* 0x3eb4 */
    char pad5[0x3ebc];     /* 0x3eb8 */
    int mode;              /* 0x7d74 */
    void *conditional;     /* 0x7d78 */
};

void t_905c(struct g_state *s, void *arg)
{
    int i;

    if (s->first) {
        g_6679c(s->first);
        s->first = 0;
    }
    for (i = 0; i <= 9; ++i) {
        if (s->slots[i]) {
            g_6679c(s->slots[i]);
            s->slots[i] = 0;
        }
    }
    if (s->one_more) {
        g_6679c(s->one_more);
        s->one_more = 0;
    }
    if (s->far_pointer) {
        g_6679c(s->far_pointer);
        s->far_pointer = 0;
    }
    g_5fbc(s);
    g_4b40(s);
    if (s->mode == 1 && s->conditional) {
        g_6679c(s->conditional);
        s->conditional = 0;
    }
    s->counter = 0x140;
    g_4b70(s, arg);
}

} /* extern "C" */

/* The neighbouring in-.text message follows the function, with alignment
 * chosen so that the string and the section-end padding land correctly. */
__asm__(".align 2");
extern "C" const char g_9134_message[] = "-nojoystick";
__asm__(".align 3");
