/* Reconstruction of the 0x26c98 row (32 bytes):
 *
 *   8b 54 24 04    mov    0x4(%esp),%edx        ; widget
 *   8b 44 24 08    mov    0x8(%esp),%eax        ; owner
 *   c7 82 bc 01 .. movl   $0x29090,0x1bc(%edx)  ; widget->mode = 0x29090
 *   50             push   %eax                  ; owner
 *   52             push   %edx                  ; widget
 *   e8 ..          call   g_1d5c4
 *   83 c4 08       add    $0x8,%esp
 *   c3             ret
 *   8d 76 00       lea    0x0(%esi),%esi        ; alignment pad
 *
 * The callback receives (widget, owner) in cdecl order, so its arguments are
 * pushed in reverse.  The widget pointer is the first parameter: the pinned
 * gcc 2.7.2.1 keeps it in %edx and the second parameter in %eax.
 */

struct g_widget {
    char reserved[0x1bc];
    int mode;                 /* at offset 0x1bc */
};

extern void g_1d5c4(void *widget, void *owner);

void t_26c98(struct g_widget *widget, void *owner)
{
    widget->mode = 0x29090;
    g_1d5c4(widget, owner);
}
