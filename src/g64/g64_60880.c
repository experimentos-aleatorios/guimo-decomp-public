/* Row 0x60880 (288 B, carrier src/g64/g64.c):
 * Load a raw sample from an open file handle into s->data / s->len,
 * accumulating total loaded bytes in g_8530c and recording error strings
 * into g_85310 on failure.
 */
#include <string.h>

struct raw_sample {
    void *data;     /* 0x00 */
    int len;        /* 0x04 */
};

extern int g_8530c;
extern char g_85310[];
extern const char g_60852[];    /* "Error reading file!" (20 B) */
extern const char g_5fe1e[];    /* "Out of memory!"      (15 B) */
extern const char g_60872[];    /* "Tell error!"         (12 B) */
extern const char g_60866[];    /* "Seek error!"         (12 B) */

extern int g_18b0(void *f, int off, int whence);
extern int g_1a40(void *f);
extern void *g_6634c(int size);
extern int g_1740(void *f, void *buf, int size);

int t_60880(struct raw_sample *s, void *f)
{
    if (g_18b0(f, 0, 2) == 1) {
        s->len = g_1a40(f);
        if (s->len != -1) {
            if (g_18b0(f, 0, 0) == 1) {
                g_8530c += s->len;
                s->data = g_6634c(s->len);
                if (s->data != 0) {
                    if (g_1740(f, s->data, s->len) == 1) {
                        return 1;
                    } else {
                        memcpy(g_85310, g_60852, 20);
                    }
                } else {
                    memcpy(g_85310, g_5fe1e, 15);
                }
            } else {
                memcpy(g_85310, g_60866, 12);
            }
        } else {
            memcpy(g_85310, g_60872, 12);
        }
    } else {
        memcpy(g_85310, g_60866, 12);
    }
    return 0;
}

__asm__(".align 4");
