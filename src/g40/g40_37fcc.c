/* CLEAN C replacement for the tail of row 0x37268 (0x37fcc..0x37ffc, 48 B):
 *
 * In game/guimo.exe, 0x37fca..0x37fcb (2 B: `8d 36`, `lea (%esi),%esi`) is the
 * COFF 4-byte .text section-end alignment pad of the TU ending at `t_37f88`
 * (0x37f88..0x37fc9, 66 B -> padded to 68 B by `.align 2`).
 *
 * A new TU begins at 0x37fcc (offset 0x00 in its COFF .o):
 *   - 0x37fcc..0x37fe8 (29 B): `t_37fcc` — C++ destructor wrapper that resets
 *     the object's vtable pointer at +0x1bc to base vtable 0x1aecc and delegates
 *     to the base destructor `g_1add0(this, flags)`.
 *   - 0x37fe9..0x37fee (6 B):  `s_37fe9` — `.text` string literal `"HELL!\0"`
 *     referenced by `t_37ffc` (`src/g25/g26.c:2336`, `g_4be20(p->world, 0x37fe9)`).
 *   - 0x37fef..0x37ffb (13 B): `.align 4` (16-byte function-start alignment pad
 *     up to `t_37ffc` at offset 0x30 in the TU).
 *
 * Compiled as a standalone TU with `src/g25/gcc.opt` + `B1.OPT`
 * (`-O3 -Wall -fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4`),
 * emits 48/48 bytes identical to `game/guimo.exe` 0x37fcc..0x37ffc and
 * `rebuild_clean2/build/G40.O` 0x2424..0x2454.
 */

extern void g_1add0(void *ctx, int flags);

void t_37fcc(void *ctx, int flags)
{
	*(void **)((char *)ctx + 0x1bc) = (void *)0x1aecc;
	g_1add0(ctx, flags);
}

const char s_37fe9[] = "HELL!";

__asm__(".align 4\n");
