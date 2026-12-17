/* src/bss/stage_bss.c — `.bss` STAGING for the two blocks that exist in the
 * target's address space but cannot come from a LINKED object yet.
 *
 * Round `s21_bss`, item S20.  `.bss` has NO file image: nothing here can ever
 * create a byte match, and no byte of this file is compared by any gate.  It
 * exists for ONE reason, the one S19 left 78 differing bytes of `crt0` on: the
 * target's `crt0.o` (source byte-exact since S1) addresses `__stubinfo`,
 * `__stklen`, `___djgpp_base_address`, `end` and friends by ABSOLUTE immediate,
 * so those symbols must resolve at the target's own addresses or every one of
 * those immediates is wrong.  `*(COMMON)` lands after `*(.bss)`, so the ONLY
 * lever on those addresses is the SIZE of the `.bss` content that precedes it.
 *
 * THE MODEL (measured, re-derivable with `python3 tools/gd/bssplan.py`):
 *
 *   .bss                    0x86c00 .. 0x8b400   (0x4800, target's own size)
 *   crt0.o's own `.bss`     0x10   @0x86c00      (sel_buf + 2 dwords)
 *   GAME's `.bss`           0x424  @0x86c10      <- staged below
 *   npxsetup.o `.bss`       0x4    @0x87034      (C2 census row, `___npxsetup`)
 *   exceptn.o `.bss`        0x1f40 @0x87038      (C2 census row 0x88f78 = end)
 *   ... the rest of the C3 chain, each member's own `.bss` ...
 *   ctime.o `.bss`          0x13f0               <- staged below (NOT linked)
 *   *(COMMON)                                   starts 0x8aa2c
 *
 * 0x424 is DERIVED, not chosen: the C2 census places npxsetup.o's 4-byte
 * `.bss` at 0x87034 (row referenced by `___npxsetup`), and 0x87034 - 0x86c00
 * (crt0's 0x10 already there) = 0x424.  The same model puts exceptn.o's
 * 0x1f40-byte block at 0x87038, and 0x87038+0x1f40 = 0x88f78, which is
 * EXACTLY the next census row — two independent rows agreeing to the byte.
 *
 * 0x13f0 is `ctime.o`'s own `.bss` size read out of the pinned `libc.a` with
 * `tools/gd/coffobj.py`.  C3 matched ctime.o's 6,180-B `.text` INSIDE the
 * target's library block, so the target links that member and this is its
 * `.bss`.  Its `.text` is NOT linked here: appending it would overflow the
 * pinned `.text` extent by 0x834 B (measured: our content ends 0x71168, the
 * extent ends 0x72158, ctime.o's text is 0x1824) — placing it at its census
 * address is the follow-up item S21, and when that lands this array goes away.
 *
 * WHAT THIS IS NOT: it is not a fudge factor tuned to an address.  Both sizes
 * are member facts; the SUM is what the member list implies, and the gate
 * clause that makes it falsifiable is that the resulting `__stubinfo` and
 * `end` must land on 0x8b240 / 0x8b29c — a 6,164-byte adjustment that either
 * reproduces the target or does not.  When the game's own globals are written
 * they replace `bss_game` one by one, and the array shrinks with them.
 */
/* ONE array, not two, for a MEASURED reason: this gcc aligns a large array to
 * 8, so two arrays of 0x424 and 0x13f0 emit 4 bytes of inter-array padding
 * (0x1818 instead of 0x1814 -- the first build did exactly that) and a 4-byte
 * error here is a 4-byte error in every `crt0` immediate this item exists to
 * fix.  The composition is documented rather than expressed in the type:
 *   [0x0000..0x0424)  the GAME's own .bss        0x86c10..0x87034
 *   [0x0424..0x1814)  libc.a(ctime.o)'s .bss     5,104 B
 */
/* S21 (round `s21_ctime`): `ctime.o` IS NOW LINKED, so its 0x13f0 B is the
 * object's own `.bss` and is no longer staged.  What remains staged is ONLY the
 * GAME's own `.bss`, 0x424 B (the derived size above) = 265 ints. */
static int bss_stage[0x109];   /* 265 ints = 1,060 B = 0x424 exactly */
