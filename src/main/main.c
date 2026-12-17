/* main.c - SCAFFOLD, NOT TARGET-DERIVED.
 *
 * The mission's A3 rebuild is `src/` -> guest GCC -> link -> strip -> one .exe.
 * crt0.o's `start` (and libc's crt1.o, which crt0.o pulls in) both reference
 * `main`, so a LINK of the current `src/` is impossible without a `main` object:
 * measured, P6's first link run printed
 *     CRT0ST.O(.data+0x92): undefined reference to `main'
 *     libc.a(crt1.o)(.text+0x312): undefined reference to `main'
 * and produced no image at all.
 *
 * The game's OWN main is unwritten game code: the target's .text runs
 * crt0.o (0x10a8..0x1550), the fio module (0x1550..0x1f60), and then the rest
 * of the game region to 0x6679c, none of which is `main` yet.  This
 * `xor eax,eax; ret` exists ONLY so the pipeline can be exercised and the A1
 * grade can be measured at all.  Every byte it contributes is reported
 * separately in the round's report; delete this file the round the real main
 * lands.
 *
 * THE CONIO REFERENCE BELOW IS A LINK-LAW SCAFFOLD (round s5_linkspec, S5):
 * the target's .data[0] is 0x69220, which is `_gppconio_init` -- the ONE
 * static-constructor entry of libc's `conio.o` (its .ctor addend is 0x10a4 and
 * its own symbol table puts `_gppconio_init` at .text+0x10a4; conio.o is
 * placed at 0x6817c in the target, and 0x6817c + 0x10a4 = 0x69220).  So the
 * target links `conio.o`, and until it is pulled by a real game call site the
 * whole `.data` sits 4 bytes early (djgpp.djl puts `*(.ctor)` BEFORE
 * `*(.data)`).  `gotoxy` is the conio entry with the most callers in the game
 * code (census: 103), i.e. the game itself is what pulls conio.o; this stub
 * call stands in for that reference and disappears with the real main.
 */
#include <conio.h>

int main(void)
{
    gotoxy(1, 1);
    return 0;
}
