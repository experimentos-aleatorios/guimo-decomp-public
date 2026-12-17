/* Reconstruction of the 0x6631c row: three absolute global loads, each
 * pushed as the sole argument of the callback at 0x6614c, followed by the
 * cdecl stack cleanup and return.  The bytes past the ret in the row are
 * inter-function alignment filling, not C semantics. */

extern "C" {

extern void g_6614c(void *);

void t_6631c(void)
{
    g_6614c(*(void **)0x85acc);
    g_6614c(*(void **)0x85abc);
    g_6614c(*(void **)0x85ac4);
}

/* Layout only: align the next .text symbol as the original object did. */
__asm__(".align 4");

}
