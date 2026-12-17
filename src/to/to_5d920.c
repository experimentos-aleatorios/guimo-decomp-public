/* Reconstruction of the 0x5d920 row from src/g25/g26.c.
 *
 * The callback receives a struct whose +8 field is a one-shot flag.
 * When it is still 1, the original announces that the door is opening
 * (call to the message routine) and then clears the flag.  The test and
 * the store are deliberately kept inside one function so the compiler
 * uses %ebx as the callee-saved holder of the parameter and emits a
 * single conditional branch over the two-instruction body.
 */
struct gate;

extern void g_5f34c(void);

void t_5d920(struct gate *p)
{
    if (((int *)p)[2] == 1) {
        g_5f34c();
        ((int *)p)[2] = 0;
    }
}

/* One trailing alignment pad, allowed by the law: 4 bytes of padding
 * after the function body, matching the 32-B layout slice. */
__asm__(".align 4");
