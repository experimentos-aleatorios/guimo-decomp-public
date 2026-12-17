/* Reconstruction for row 0x32138:
 * mov 0x4(%esp),%edx ; mov 0x8(%esp),%eax
 * movl $0x1aecc,0x1bc(%edx)
 * push %eax ; push %edx ; call 0x1add0 ; add $8,%esp ; ret
 */
extern void g_1add0(void *arg0, void *arg1);

void t_32138(unsigned char *base, void *value)
{
    *(unsigned int *)(base + 0x1bc) = 0x1aeccU;
    g_1add0(base, value);
}
