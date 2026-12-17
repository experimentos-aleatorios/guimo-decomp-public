/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/*
 * Row 0x3510..0x3720 (528 B): RLE compressor (two-pass: state=1 measures
 * output length and allocates buffer via g_667b0; state=0 encodes literal
 * and repeat runs into the allocated buffer; state=2 exits).
 *
 * Covers both 0x3510..0x36e4 (468 B) and 0x36e4..0x3720 (60 B, previously
 * byte-smuggled as const char t_036e4[60] in src/g61/g61.c:26-40).
 * Trailing __asm__(".align 4") reproduces the 14-B 16-byte alignment pad
 * (0x3712..0x3720: two 7-B lea 0(%esi,%eiz,1),%esi NOPs) emitted before
 * the next function in the original TU.
 */
typedef struct {
    char pad[8];
    unsigned char *buf;
} G62;

extern void *g_667b0(int);

int t_03510(G62 *d, unsigned char **out_buf, int *out_len)
{
    int state = 1;
    unsigned char letter;
    unsigned char *base;
    int len;
    int i;
    int start;
    int k;
    int j;
    int m;
    int cnt;
    int end = 0xfa00;

    do {
        len = 0;
        i = 0;
        start = 0;
        k = 0;
        do {
            letter = d->buf[i];
            j = i + 1;
            while (d->buf[j] == letter) {
                j++;
                cnt = j - i;
                if (cnt == 0x80)
                    break;
                if (j == 0xfa00) {
                    if (cnt > 2)
                        goto big;
                    if (k == 0) {
                        k = 1;
                        start = i;
                    }
                    break;
                }
            }
            if (j - i <= 2) {
                if (k == 0) {
                    k = 1;
                    start = i;
                } else if (i - start + 1 > 0x7f) {
                    switch (state) {
                    case 0:
                        base[len] = 0xff;
                        len++;
                        for (m = start; m < start + 0x80; m++) {
                            base[len] = d->buf[m];
                            len++;
                        }
                        break;
                    case 1:
                        len += 0x81;
                        break;
                    }
                    j = start + 0x80;
                    k = 0;
                }
            } else {
            big:
                switch (state) {
                case 0:
                    if (k == 1) {
                        base[len] = (unsigned char)((i - start - 1) | 0x80);
                        len++;
                        for (m = start; m < i; m++) {
                            base[len] = d->buf[m];
                            len++;
                        }
                    }
                    base[len] = (unsigned char)(j - i - 1);
                    len++;
                    base[len] = letter;
                    len++;
                    break;
                case 1:
                    if (k == 1)
                        len += i - start + 1;
                    len += 2;
                    break;
                }
                k = 0;
            }
            i = j;
        } while (i < end);

        switch (state) {
        case 1:
            len++;
            base = (unsigned char *)g_667b0(len);
            if (!base)
                return 0;
            state = 0;
            break;
        case 0:
            base[len] = 0;
            len++;
            *out_buf = base;
            state = 2;
            break;
        }
    } while (state != 2);

    *out_len = len;
    return 1;
}

__asm__(".align 4");
