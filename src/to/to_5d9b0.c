/* Reconstruction of 0x5d9b0 (32-byte slice):
 *   push ebx; mov 0x8(esp),ebx; mov 0x18(ebx),eax
 *   test eax,eax; je done; push eax; call g_65084
 *   movl $0,0x18(ebx); add esp,4; pop ebx; ret
 * plus the two-byte lea (esi),esi alignment filler.
 */
typedef struct {
    char reserved[0x18];
    void *handle;
} g_obj;

extern void g_65084(void *);

void t_5d9b0(g_obj *p)
{
    void *h = p->handle;
    if (h != 0) {
        g_65084(h);
        p->handle = 0;
    }
}
