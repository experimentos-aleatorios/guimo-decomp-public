/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Row 0x52fc..0x587c (1,408 B, src/g61/g61.c carrier) -- .BK/.AT level-sheet
 * loader and 20x12 16x16 tile packer/composite.
 *
 * Function body: 0x52fc..0x582e (1,330 B, framed prologue `sub $0xb0,%esp`).
 * Trailing data/pad: 0x582e..0x587c (78 B: seven NUL-terminated strings for
 * the following row 0x587c plus 5-B `.align 4` pad `90 8d 74 26 00`).
 *
 * Compiled as C++ (`-x c++`, triggered by `extern "C"`) under the g25/g61 flag
 * chain plus `-fno-omit-frame-pointer`:
 *   built 1408 B target 1408 B; compared 1408 B after call-mask, differing: 0
 *   13/13 call targets exact; 0 unmasked non-call byte diffs; -Wall clean;
 *   lawcheck.py --strict-code CLEAN.
 */
#include <string.h>

extern "C" {

extern int g_67bfc(void *buf, const void *fmt, ...);
extern int g_21e0(void *h, void *name, void *w, void *h2);
extern int g_1f60(void *h, void *name, void *dst, int mode, int size);
extern void *g_667b0(int size);
extern void g_6679c(void *p);

struct MaaRec {
    unsigned short tiles[32];
    int count;
    int pad44;
};

struct Level {
    void *fh;
    char pad0004[0x630];
    unsigned char *bank[10];
    int num_banks;
    char pad0660[0x10];
    unsigned char tile_bank[2400];
    int tile_off[2400];
    unsigned char at[2400];
    char pad3eb0[0xc];
    MaaRec maa[216];
    char pad7b7c[0x30];
    int num_maa;
};

int t_52fc(Level *p, char *pref)
{
    char bk[0x30];
    char at[0x30];
    unsigned short w, h;
    int col, row, dst, n;
    unsigned char *tmp;
    int i;
    int y, x;

    n = 0;
    tmp = (unsigned char *)g_667b0(0xf000);
    if (!tmp) {
        g_6679c(0);
        return -2;
    }
    p->num_banks = 0;
    for (i = 0; i <= 9; i++) {
        g_67bfc(bk, (const void *)0x52e8, pref, i);
        g_67bfc(at, (const void *)0x52f0, pref, i);
        if (g_21e0(p->fh, bk, &w, &h) != 1) {
            if (p->num_banks == 0)
                return -2;
            return 1;
        }
        if (w != 0x140 || h != 0xc8) {
            while (--i >= 0) {
                g_6679c(p->bank[i]);
                p->bank[i] = 0;
            }
            return -2;
        }
        w = 0x140;
        h = 0xc0;
        p->bank[i] = (unsigned char *)g_667b0(0xf000);
        if (!p->bank[i]) {
            while (--i >= 0) {
                g_6679c(p->bank[i]);
                p->bank[i] = 0;
            }
            return -2;
        }
        if (g_1f60(p->fh, bk, p->bank[i], 4, w * h) != 1) {
            for (; i >= 0; i--) {
                g_6679c(p->bank[i]);
                p->bank[i] = 0;
            }
            return -2;
        }
        if (g_1f60(p->fh, at, p->at + n, 0, 0xf0) != 1) {
            for (; i >= 0; i--) {
                g_6679c(p->bank[i]);
                p->bank[i] = 0;
            }
            return -2;
        }
        for (row = 0, dst = 0; row <= 0xbf; row += 0x10) {
            for (col = 0; col <= 0x13f; col += 0x10) {
                int skip = 0;
                if (i != 0 || row != 0) {
                    int sum = 0;
                    for (y = row; y < row + 0x10; y++)
                        for (x = col; x < col + 0x10; x++)
                            sum += (p->bank[i] + y * 0x140)[x];
                    if (sum == 0) {
                        skip = 1;
                        for (int rec = 0; rec < p->num_maa; rec++) {
                            for (int y2 = 0; y2 < p->maa[rec].count; y2++) {
                                if (p->maa[rec].tiles[y2] == n) {
                                    skip = 0;
                                    break;
                                }
                            }
                        }
                    }
                }
                p->tile_off[n] = dst;
                ((unsigned char *)p)[0x670 + n] = i;
                n++;
                if (!skip) {
                    for (y = row; y < row + 0x10; y++) {
                        memcpy(tmp + dst, p->bank[i] + y * 0x140 + col, 16);
                        dst += 16;
                    }
                }
            }
        }
        memcpy(p->bank[i], tmp, 0xfa00);
        p->num_banks++;
    }
    g_6679c(tmp);
    return 1;
}

extern const char t_582e[] = "%s.WAL";
extern const char t_5835[] = "DATA\\";
extern const char t_583b[] = "%sMETEOR.SPB";
extern const char t_5848[] = "%sBAT.SPB";
extern const char t_5852[] = "%sPHANTOM.SPB";
extern const char t_5860[] = "%sLEAF.SPB";
extern const char t_586b[] = "%sSATEL.SPB";
__asm__(".align 4");

}
