/* cand_r1.c -- readable reconstruction for row 0x65438.
 *
 * One frameless function copies the word at 0x859e4 into 0x859e8 and returns.
 * The target's compiler chain appends a four-byte alignment nop after the
 * function's `ret`+`nop` tail to reach a 16-byte boundary.
 */
void t_65438(void)
{
    *(unsigned int *)0x859e8 = *(unsigned int *)0x859e4;
}

__asm__(".align 4");
