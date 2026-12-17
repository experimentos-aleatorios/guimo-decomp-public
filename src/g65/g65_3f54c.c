/* 16-B lock-end marker: a trivial body ends with `ret`; the following
 * inter-function alignment pad is gas 2.7's 15-byte `eb 0d` + 13 `nop`s. */
void t_3f54c(void)
{
    return;
}
__asm__(".align 4");
