/* Exact-match C decompilation of 0x4c01c..0x4c6d0 (1,716 B = 16 B "?" literal
 * + .align 4 prefix + 672 B t_4c02c + 1,028 B t_4c2cc body).
 *
 * Replacing `extern char g_4c01c[]` in `src/g61/g61_4c02c.c` with the real C
 * string literal `"?"` reproduces the true 1997 COFF TU B head at `0x4c01c`:
 *   0x4c01c..0x4c01d: 3f 00                       LC0: .ascii "?\0"
 *   0x4c01e..0x4c02b: 8d b4 26 00 00 00 00 (x2)   .align 4 (14 B)
 *   0x4c02c..0x4c2cb: t_4c02c (672 B)
 *   0x4c2cc..0x4c6cf: t_4c2cc (1,028 B kept; ret+pad at 0x4c6d0)
 *
 * Compiled with src/g25/gcc.opt + B1.OPT:
 *   -O3 -Wall -fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4
 */
extern unsigned int strlen(const char *);
extern void g_6810c(char *, const char *);
extern void g_67484(char *, char *);

int t_4c02c(char *table, char *b60)
{
    char buf[0x100];
    char *q = "?";
    unsigned int i;
    int j, k;

    buf[0] = 0;

    for (i = 0; i < strlen(b60); i++) {
        char c = b60[i];
        if ((unsigned char)(c + 0xd0) > 9)
            return 0;
        *q = c;
        g_6810c(buf, q);
    }

    for (j = 0, i = 0; i < strlen(b60); j++, i++) {
        if ((i & 1) == 0)
            buf[j] = b60[((strlen(b60) - 1) & ~1) - i];
        else
            buf[j] = b60[i];
    }
    buf[j] = 0;

    g_67484(b60, buf);

    for (i = 0; i < strlen(b60); i++)
        b60[i] = *(table + i * 11 + b60[i] - 0x30);

    for (i = 0; i < strlen(b60); i++) {
        char c = b60[i];
        if ((unsigned char)(c + 0xd0) <= 9) {
            if (!(i & 1)) {
                b60[i] = c + 1;
                if (b60[i] > 0x39)
                    b60[i] = 0x30;
            } else {
                b60[i] = c - 1;
                if (b60[i] < 0x30)
                    b60[i] = 0x39;
            }
        } else {
            if (!(i & 1)) {
                b60[i] = c - 1;
                if (b60[i] < 0x41)
                    b60[i] = 0x5a;
            } else {
                b60[i] = c + 1;
                if (b60[i] > 0x5a)
                    b60[i] = 0x41;
            }
        }
    }

    k = strlen(b60) >> 1;
    for (j = 0, i = 0; i < (strlen(b60) >> 1); j++, i++) {
        k--;
        buf[j] = b60[k];
    }

    k = strlen(b60);
    i = strlen(b60) >> 1;
    for (j = i; i < strlen(b60); j++, i++) {
        k--;
        buf[j] = b60[k];
    }
    buf[strlen(b60)] = 0;

    g_67484(b60, buf);

    return 1;
}

extern int g_67858();
extern int g_687e4();
extern void g_68264(int, int);
extern void g_683ac(int);
extern int g_68bb0();

typedef struct {
    unsigned char pad1[0x1d];
    unsigned char ah;                            /* +0x1d (BYTEREGS ah) */
    unsigned char pad2[0x24 - 0x1e];
} REGS;                                          /* 36 B = union REGS */

int t_4c2cc(int arg1, char *s, int arg3, int x, int y, int color, int color2,
             int arg8, int arg9)
{
    int cursor = 0;
    int ret = 0;
    unsigned short key;
    char c;
    char scan;
    REGS r;
    int i;
    int e;
    int n;

    do {
        g_683ac(color);                          /* textcolor(arg6) */
        g_68264(x, y);                           /* gotoxy(arg4, arg5) */
        g_68bb0("%s", s);             /* cprintf("%s", s) */
        if (strlen(s) < arg3)
            g_68bb0(" ");            /* cprintf(" ") */
        g_68264(x + cursor, y);                  /* gotoxy(arg4+cursor, arg5) */
        r.ah = 0;
        while (!g_687e4())
            ;
        key = g_67858(0x16, &r, &r);             /* int86(0x16,&r,&r) */
        c = key;
        scan = key >> 8;
        if (c > 0) {
            switch (c) {
            case 8:                              /* Backspace */
                if (cursor > 0)
                    s[cursor - 1] = s[cursor];
                if (strlen(s))
                    for (i = cursor; i <= strlen(s); i++)
                        s[i] = s[i + 1];
                if (cursor > 0)
                    cursor--;
                break;
            case 9:                              /* Tab -> return */
                ret = 9;
                goto done;
            case 13:                             /* Enter -> return */
                ret = 13;
                goto done;
            case 27:                             /* Esc -> return */
                ret = 27;
                goto done;
            default: {                           /* insert */
                if (arg8 == 1 && (unsigned char)(c + 0xd0) > 9)
                    break;
                if (cursor < strlen(s)) {
                    e = strlen(s);
                    if (e == arg3)
                        n = e - 1;
                    else
                        n = strlen(s);
                    for (i = n; i > cursor; i--)
                        s[i] = s[i - 1];
                    s[cursor] = c;
                    s[n + 1] = 0;
                    if (cursor < strlen(s) - 1)
                        cursor++;
                } else {
                    if (cursor < arg3 - 1)
                        cursor++;
                    "?"[0] = c;
                    g_6810c(s, "?");
                }
                if (arg9 == 1 && cursor == arg3 - 1) {
                    ret = 1;
                    goto done;
                }
                break;
            }
            }
        } else {
            switch (scan) {
            case 0x47:                           /* Home */
                cursor = 0;
                break;
            case 0x4b:                           /* Left */
                if (cursor > 0) {
                    cursor--;
                    break;
                }
                if (arg9 == 1) {
                    ret = 0x4b;
                    goto done;
                }
                break;
            case 0x4d:                           /* Right */
                if (strlen(s) != 0 && cursor < strlen(s) - 1)
                    cursor++;
                else if (arg9 == 1)
                    ret = 0x4d;
                if (cursor >= arg3) {
                    cursor = arg3 - 1;
                    if (arg9 == 1) {
                        ret = 0x4d;
                        goto done;
                    }
                }
                break;
            case 0x4f:                           /* End */
                cursor = strlen(s);
                if (cursor >= arg3)
                    cursor = arg3 - 1;
                break;
            case 0x48:                           /* Up */
                ret = scan;
                break;
            case 0x50:                           /* Down */
                ret = scan;
                break;
            case 0x53:                           /* Delete */
                for (i = cursor; i <= strlen(s); i++)
                    s[i] = s[i + 1];
                break;
            default:
                break;
            }
        }
    } while (ret == 0);

done:
    g_683ac(color2);                             /* textcolor(arg7) */
    g_68264(x, y);
    g_68bb0("%s", s);
    g_68264(x, y);
    return ret;
}
