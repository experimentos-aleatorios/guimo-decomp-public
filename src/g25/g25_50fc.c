/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Row 0x50fc (416 B, src/g25/g25.c) -- level constructor / loader orchestrator.
 *
 * Stores `c` at `*(int *)a`, allocates the level surface via `g_529c(a)`, and
 * runs the eight ordered loading predicates (`g_5d6c`, `g_52fc`, `g_5bcc`,
 * `g_5cac`, `g_587c`, `g_5eac`, `g_4ad0`, `g_5e0c`).  Returns 1 on full
 * success, 4 if surface allocation fails, or 3 after tearing down every stage
 * already initialized.
 */
extern int g_529c(void *a);
extern int g_5d6c(void *a, void *b);
extern int g_52fc(void *a, void *b);
extern int g_5bcc(void *a, void *b);
extern int g_5cac(void *a, void *b);
extern int g_587c(void *a, void *b);
extern int g_5eac(void *a, void *b);
extern int g_4ad0(void *a, void *b);
extern int g_5e0c(void *a, void *b);
extern void g_4b40(void *a);
extern void g_5fbc(void *a);
extern void g_60dc(void *a);
extern void g_5f8c(void *a);
extern void g_5f4c(void *a);
extern void g_5f1c(void *a);

int t_050fc(void *a, void *b, int c)
{
    int ret;

    *(int *)a = c;
    if (g_529c(a) == 1) {
        if (g_5d6c(a, b) == 1 && g_52fc(a, b) == 1) {
            if (g_5bcc(a, b) == 1) {
                if (g_5cac(a, b) == 1) {
                    if (g_587c(a, b) == 1) {
                        if (g_5eac(a, b) == 1) {
                            if (g_4ad0(a, b) == 1) {
                                if (g_5e0c(a, b) == 1) {
                                    return 1;
                                } else {
                                    ret = 3;
                                    g_4b40(a);
                                    g_5fbc(a);
                                    g_60dc(a);
                                    g_5f8c(a);
                                    g_5f4c(a);
                                    g_5f1c(a);
                                }
                            } else {
                                ret = 3;
                                g_5fbc(a);
                                g_60dc(a);
                                g_5f8c(a);
                                g_5f4c(a);
                                g_5f1c(a);
                            }
                        } else {
                            ret = 3;
                            g_5fbc(a);
                            g_60dc(a);
                            g_5f8c(a);
                            g_5f4c(a);
                            g_5f1c(a);
                        }
                    } else {
                        ret = 3;
                        g_60dc(a);
                        g_5f8c(a);
                        g_5f4c(a);
                        g_5f1c(a);
                    }
                } else {
                    ret = 3;
                    g_5f8c(a);
                    g_5f4c(a);
                    g_5f1c(a);
                }
            } else {
                ret = 3;
                g_5f4c(a);
                g_5f1c(a);
            }
        } else {
            ret = 3;
            g_5f1c(a);
        }
    } else {
        ret = 4;
    }
    return ret;
}
