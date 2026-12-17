/* Reconstruction of 0x5d940: store the second argument into the
   fourth word of the structure pointed to by the first argument.
   Frameless -O3 code: mov 0x4(%esp),%edx / mov 0x8(%esp),%eax /
   mov %eax,0xc(%edx) / ret, followed by the compiler's jump pad. */

struct slot_set {
    int slot[3];
    int value;
};

void t_5d940(struct slot_set *set, int value)
{
    set->value = value;
}

/* Layout pad emitted after the function (zero-fill alignment slot). */
__asm__(".align 4");
