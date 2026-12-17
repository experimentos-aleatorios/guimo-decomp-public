/* row 0x5ecbc -- Sound Blaster init / detect reconstruction */
#include <pc.h>
#include <sys/segments.h>
#include <dpmi.h>
#include <string.h>

extern unsigned char g_86c1c;
extern unsigned char g_86c20;
extern unsigned char g_86c24;
extern unsigned short g_86c28;
extern int g_86c2c;
extern __dpmi_paddr g_86c34;
extern __dpmi_paddr g_86c3c;
extern _go32_dpmi_seginfo g_86c44;
extern unsigned short g_8528c;
extern int g_85294;
extern int g_8529c;
extern int g_852f0;
extern int g_852f4;
extern int g_852f8[2];
extern int g_85300[2];
extern int g_85308;
extern char g_852a0[];

extern int g_5e698(void);
extern int g_6a49c(int, int *);
extern int g_6a4d8(int);
extern int g_67c94(void *, unsigned long);
extern int g_67c3c(void *, unsigned long);
extern int g_5e2e4(void);
extern int g_5e180(void);
extern int g_643f4(void);
extern int g_60080(void);
extern int g_6a354(int, __dpmi_paddr *);
extern int g_6a380(int, __dpmi_paddr *);
extern void g_5dff0(int);
extern void g_5df90(int);
extern void g_5ffd0(void);
extern void g_64394(void);
extern void g_5de70(int);
extern void g_5e1c4(int, int);
extern void g_5e0b0(int);
extern void g_5e040(int);
extern void g_5e254(int, int);
extern void g_5e120(int);
extern int g_6809c(_go32_dpmi_seginfo *);

extern void g_5e9ec(void);
extern void g_5f42c(void);
extern void g_5f41c(void);
extern const char g_5eb6a[];
extern const char g_5eb90[];
extern const char g_5ebb3[];
extern const char g_5ebdc[];
extern const char g_5ec19[];
extern const char g_5ec52[];
extern const char g_5ec93[];

static inline int alloc_dma_buf(int bytes, unsigned short *dos_seg)
{
    int seg[16];
    int sel[16];
    int paragraphs;
    int i;

    paragraphs = bytes / 16;
    if (bytes % 16)
        paragraphs++;
    i = -1;
    do {
        i++;
        if (i > 15)
            return 0;
        seg[i] = g_6a49c(paragraphs, &sel[i]);
        if (seg[i] == -1)
            return 0;
    } while (((seg[i] << 4) >> 16) != (((seg[i] << 4) + bytes - 1) >> 16));

    *dos_seg = seg[i];
    g_86c28 = sel[i];
    for (i--; i >= 0; i--)
        g_6a4d8(sel[i]);
    return 1;
}

int t_5ecbc(int rate)
{
    unsigned short dos_seg;
    int ret;
    int linear_addr;
    unsigned char mask;
    unsigned char lock_err;

    ret = g_5e698();
    if (ret == 0) {
        if (!alloc_dma_buf(96, &dos_seg)) {
            memcpy(g_852a0, g_5eb6a, 38);
            return 1;
        }

        linear_addr = dos_seg << 4;
        g_852f8[0] = linear_addr;
        g_852f8[1] = linear_addr + 0x30;
        g_85300[0] = linear_addr;
        g_85300[1] = linear_addr + 0x18;

        g_86c20 = inportb(0x21);
        g_86c24 = inportb(0xa1);
        if (g_85294 < 8) {
            g_86c2c = g_85294 + 8;
            mask = 1 << g_85294;
            mask = ~mask;
            outportb(0x21, g_86c20 & mask);
        } else {
            g_86c2c = g_85294 + 0x68;
            mask = 1 << (g_85294 - 8);
            mask = ~mask;
            outportb(0x21, g_86c20 & 0xfb);
            outportb(0xa1, g_86c24 & mask);
        }

        g_86c44.pm_offset = (unsigned long)g_5e9ec;
        g_86c44.pm_selector = _my_cs();
        g_6809c(&g_86c44);
        g_86c3c.offset32 = g_86c44.pm_offset;
        g_86c3c.selector = g_86c44.pm_selector;

        lock_err = 0;
        if (g_67c94((void *)g_5f42c, (unsigned long)g_5f41c - (unsigned long)g_5f42c) != 0 ||
            g_67c3c(g_852f8, sizeof(g_852f8)) != 0 ||
            g_67c3c(&g_852f8[0], sizeof(g_852f8[0])) != 0 ||
            g_67c3c(g_85300, sizeof(g_85300)) != 0 ||
            g_67c3c(&g_85300[0], sizeof(g_85300[0])) != 0 ||
            g_67c3c(&g_85308, sizeof(g_85308)) != 0 ||
            g_67c3c(&g_852f0, sizeof(g_852f0)) != 0 ||
            g_67c3c(&g_852f4, sizeof(g_852f4)) != 0 ||
            g_67c3c(&g_86c1c, sizeof(g_86c1c)) != 0 ||
            g_67c3c(&g_86c20, sizeof(g_86c20)) != 0 ||
            g_67c3c(&g_86c24, sizeof(g_86c24)) != 0 ||
            g_67c3c(&g_86c28, sizeof(g_86c28)) != 0 ||
            g_67c3c(&g_86c2c, sizeof(g_86c2c)) != 0 ||
            g_67c3c(&g_86c34, sizeof(g_86c34)) != 0 ||
            g_67c3c(&g_86c3c, sizeof(g_86c3c)) != 0 ||
            g_67c3c(&g_86c44, sizeof(g_86c44)) != 0 ||
            !g_5e2e4() ||
            !g_5e180() ||
            !g_643f4() ||
            !g_60080())
            lock_err = 1;
        if (lock_err) {
            memcpy(g_852a0, g_5eb90, 35);
            return 1;
        }

        g_85308 = 0;
        g_852f0 = rate;
        switch (rate) {
        case 11025:
            g_852f4 = 0;
            break;
        case 22050:
            g_852f4 = 1;
            break;
        case 44100:
            g_852f4 = 3;
            break;
        default:
            g_852f4 = 0;
            break;
        }
        if (g_852f0 < 11025) {
            g_852f0 = 11025;
            g_852f4 = 0;
        }
        if (g_8529c >= 0x400) {
            if (g_852f0 > 44100) {
                g_852f0 = 44100;
                g_852f4 = 3;
            }
        } else if (g_8529c >= 0x300) {
            if (g_852f0 > 22050) {
                g_852f0 = 22050;
                g_852f4 = 1;
            }
        } else if (g_8529c > 0x202) {
            if (g_852f0 > 44100) {
                g_852f0 = 44100;
                g_852f4 = 3;
            }
        } else {
            if (g_852f0 > 22050) {
                g_852f0 = 22050;
                g_852f4 = 1;
            }
        }

        g_6a354(g_86c2c, &g_86c34);
        g_6a380(g_86c2c, &g_86c3c);

        if (g_8529c > 0x202) {
            if (g_8529c >= 0x300 && g_8529c < 0x400)
                g_5dff0(g_852f0 * 2);
            else
                g_5dff0(g_852f0);
        } else {
            g_5df90(g_852f0);
        }

        g_5ffd0();
        g_64394();
        g_5de70(0xd1);

        if (g_8529c >= 0x400) {
            g_5e1c4(g_852f8[0], 0x5f);
            g_5de70(0xc4);
            g_5de70(0x20);
            g_5de70(0x2f);
            g_5de70(0);
        } else if (g_8529c >= 0x300) {
            outportb(g_8528c - 2, 0x0e);
            g_86c1c = inportb(g_8528c - 1);
            outportb(g_8528c - 2, 0x0e);
            outportb(g_8528c - 1, g_86c1c | 0x22);
            g_5e1c4(g_852f8[0], 0x5f);
            g_5e0b0(0x2f);
        } else if (g_8529c > 0x202) {
            g_5e1c4(g_852f8[0], 0x5f);
            g_5e0b0(0x2f);
        } else if (g_8529c >= 0x200) {
            g_5e1c4(g_85300[0], 0x2f);
            g_5e040(0x17);
        } else {
            g_5e254(g_85300[0], 0x17);
            g_5e120(0x17);
        }
    } else if (ret == 2) {
        memcpy(g_852a0, g_5ebb3, 41);
    } else if (ret == 3) {
        memcpy(g_852a0, g_5ebdc, 61);
    } else if (ret == 4) {
        memcpy(g_852a0, g_5ec19, 57);
    } else if (ret == 5) {
        memcpy(g_852a0, g_5ec52, 65);
    } else if (ret == 1) {
        memcpy(g_852a0, g_5ec93, 40);
    }
    return ret;
}
