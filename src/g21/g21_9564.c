/* 0x9564 (68 B): reset the MIDI interface, then poll it for readiness.
 *
 * Write 0xff to the status port, then wait for the low two bits to clear,
 * giving up after 60000 samples.  Returns 1 when the port cleared, 0 on
 * timeout.  `mask` is a variable (the target keeps it in %cl), and the count
 * is re-checked after the loop so both exits share one failure tail.
 *
 * inportb/outportb are the DJGPP <pc.h> inline forms for the two privileged
 * port instructions; no inline assembly appears in this source.
 */
#include <pc.h>

/* Keep this function at a 16-byte object offset: the compiler emits an
 * alignment pad inside the body, whose length depends on that offset. */
__asm__(".balign 16");

int t_9564(void)
{
    int n = 0;
    unsigned char mask = 3;

    outportb(0x201, 0xff);              /* MIDI reset */
    while (1) {
        if (n > 0xea5f)                 /* too many samples: give up */
            break;
        if ((inportb(0x201) & mask) == 0)
            break;                      /* the interface answered */
        n++;
    }
    if (n > 0xea5f)                     /* which condition stopped us? */
        return 0;
    return 1;
}
