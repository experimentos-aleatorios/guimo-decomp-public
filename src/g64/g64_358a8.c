/* MATCHED -- row 0x358a8 (496 B, src/g64/g64.c).
 *
 * Rising-platform actor tick `t_358a8(s)`:
 *   - One-shot init (`s->f1c8 == 1`): clears `f1c8` and copies spawn/home
 *     coordinates `f28, f2c` into `f194, f198`.
 *   - Early exits: returns 0 if `!g_9940(s)` (inactive/offscreen), or 1 if
 *     `s->ff0 != 0`.
 *   - Toggles `s->f1c0` between 0 and 3 and mirrors the previous value into
 *     `s->f9c`.
 *   - Calls `g_14aa0(s)`; when the result is 1, 4, or 5 and `s->other->mode == 1`,
 *     notifies `s->other` via `g_9900` (message 8, preceded by message 9 when
 *     `s->f9c == s->other->f9c`), gated on `s->other->obj_enable != 1 ||
 *     s->other->obj == s`.
 *   - Sets `s->f9c = 3` and dispatches on `s->mode`:
 *       case 3: steps upward via `g_35cc8(s)` (overhead clearance check);
 *       case 4: when `s->f70 == 1`, restores `f194/f198` from `f28/f2c`, calls
 *               `g_16c20(s)`, clears `f1c4 = 0`, calls `g_19540(s, 0, 0)`, and
 *               plays sound `g_165f0(s, s->f5c[0])`.
 *   - When `s->f1c4 == 1`, dispatches the landing callback `0x35a98` (`t_35a98`)
 *     via `g_169f0(s, (void *)0x35a98)`.
 *   - When `s->ff0 == 0 && s->f1c4 == 0`, re-arms `s->mode = 1; s->f1c4 = 1`.
 *   - Advances animation via `g_9e60(s)` and returns 1.
 *
 * Compiled with plain C (cc1 2.7.2.1) and the default g64 flag chain
 * (`src/g25/gcc.opt` + B1: `-O3 -Wall -fomit-frame-pointer -m486
 *  -malign-functions=4 -malign-loops=2 -malign-jumps=4`), no EXTRA_FLAGS.
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Actor {
    u8 pad0[0x28];
    u32 f28;                     /* +0x28 */
    u32 f2c;                     /* +0x2c */
    u8 pad30[0x5c - 0x30];
    int *f5c;                    /* +0x5c */
    u8 pad60[0x70 - 0x60];
    int f70;                     /* +0x70 */
    u8 pad74[0x9c - 0x74];
    int f9c;                     /* +0x9c */
    int pada0;
    int mode;                    /* +0xa4 */
    int pada8;
    struct Actor *other;         /* +0xac */
    u8 padb0[0xd4 - 0xb0];
    int obj_enable;              /* +0xd4 */
    u8 padd8[0xe8 - 0xd8];
    struct Actor *obj;           /* +0xe8 */
    int padec;
    int ff0;                     /* +0xf0 */
    u8 padf4[0x194 - 0xf4];
    u32 f194;                    /* +0x194 */
    u32 f198;                    /* +0x198 */
    u8 pad19c[0x1c0 - 0x19c];
    int f1c0;                    /* +0x1c0 */
    int f1c4;                    /* +0x1c4 */
    int f1c8;                    /* +0x1c8 */
} Actor;

extern int g_9940(Actor *);
extern int g_14aa0(Actor *);
extern void g_9900(Actor *, int, Actor *);
extern void g_35cc8(Actor *);
extern void g_16c20(Actor *);
extern void g_19540(Actor *, int, int);
extern void g_165f0(Actor *, int);
extern void g_169f0(Actor *, void *);
extern void g_9e60(Actor *);

int t_358a8(Actor *s)
{
    int r;

    if (s->f1c8 == 1) {
        s->f1c8 = 0;
        s->f194 = s->f28;
        s->f198 = s->f2c;
    }

    if (!g_9940(s))
        return 0;

    if (s->ff0 != 0)
        return 1;

    switch (s->f1c0) {
    case 0:
        s->f9c = 0;
        s->f1c0 = 3;
        break;
    case 3:
        s->f9c = 3;
        s->f1c0 = 0;
        break;
    }

    r = g_14aa0(s);
    if (r == 1 || r == 4 || r == 5) {
        if (s->other->mode == 1) {
            if (s->f9c != s->other->f9c) {
                if (s->other->obj_enable != 1 || s->other->obj == s)
                    g_9900(s, 8, s->other);
            } else {
                if (s->other->obj_enable != 1 || s->other->obj == s) {
                    g_9900(s, 9, s->other);
                    g_9900(s, 8, s->other);
                }
            }
        }
    }

    s->f9c = 3;

    switch (s->mode) {
    case 3:
        g_35cc8(s);
        break;
    case 4:
        if (s->f70 == 1) {
            s->f194 = s->f28;
            s->f198 = s->f2c;
            g_16c20(s);
            s->f1c4 = 0;
            g_19540(s, 0, 0);
            g_165f0(s, s->f5c[0]);
        }
        break;
    }

    if (s->f1c4 == 1)
        g_169f0(s, (void *)0x35a98);

    if (s->ff0 == 0 && s->f1c4 == 0) {
        s->mode = 1;
        s->f1c4 = 1;
    }

    g_9e60(s);
    return 1;
}
