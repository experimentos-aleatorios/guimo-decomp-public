/* Readable reconstruction of row 0xa750 (64 B): a small state toggle.
 *
 * The object argument has a halt/owner flag at +0x108 and a mode word at
 * +0x9c.  If the object is halted (flag == 1) the routine returns at once;
 * otherwise mode 3 is cleared and every other mode is set to 3.  The branch
 * layout (including the 13 nops between the two return paths) is reproduced
 * by the compiler's jump alignment; one trailing .align pad supplies the
 * final 4 B of the 64-B slice. */
struct a750_object {
    char before_mode[0x9c];
    int mode;
    char before_halt[0x108 - 0xa0];
    int halt;
};

void t_a750(struct a750_object *obj)
{
    if (obj->halt == 1)
        return;
    if (obj->mode == 3)
        obj->mode = 0;
    else
        obj->mode = 3;
}

__asm__(".align 4");
