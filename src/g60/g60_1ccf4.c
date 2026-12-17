/* READABLE head of the NEXT input section (section base 0x1ccf4, 4 mod 16).
 *
 * The row slice 0x1c900..0x1cd34 ends 64 B into the next assembly unit.  Its
 * first four functions have empty bodies (each is a bare `ret`), so the bytes
 * at +0x3f4/+0x404/+0x414/+0x424 are four `ret`s on gas's section-relative
 * 16-B grid.  The fifth function starts at +0x40 = 0x1cd34, i.e. exactly at
 * the slice end; its body (0x1cd34..0x1cd69) is reconstructed here as well
 * (measured: 56 B, 0 differing with both `e8` call windows masked), but only
 * the 15-B alignment pad before it is inside the row's compared 64 B.
 *
 * Measured link law (lab/twotu.py L1): the pinned ld places this object's
 * .text at the previous object's end with no padding, so `_n_1ccf4` lands at
 * row offset +0x3f4, `_n_1cd04` at +0x404, `_n_1cd14` at +0x414, `_n_1cd24` at
 * +0x424, and `t_1cd34` at +0x40 = 0x1cd34.
 */
extern "C" void n_1ccf4(void) {}
extern "C" void n_1cd04(void) {}
extern "C" void n_1cd14(void) {}
extern "C" void n_1cd24(void) {}

extern int g_108d0(void *);

extern "C" void t_1cd34(char *self)
{
    if (g_108d0(self) == 1)
        *(int *)(self + 0x214) = 1;
    if (g_108d0(self) == 0)
        *(int *)(self + 0x214) = 0;
}
