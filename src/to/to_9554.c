/* Row 0x9554: tiny external function clearing the int pointed to by its
   first stack argument.  With the row's frameless -O3 chain the body is
   `mov 0x4(%esp),%eax; movl $0x0,(%eax); ret` (8 bytes); the 4-byte tail
   `8d 74 26 00` is the compiler's next-function alignment padding, produced
   here by the single allowed trailing layout pad. */
void t_9554(int *p)
{
    *p = 0;
}

__asm__(".align 4");
