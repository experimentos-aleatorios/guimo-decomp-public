/* Reconstruction of row 0x2f538.
 *
 * The entry receives one pointer (at 4(%esp)).  At offset 0xac of that
 * structure lives a pointer to an inner structure; the inner structure's
 * 32-bit field at 0x20 is a kind selector, and its 32-bit field at 0xd4 is
 * cleared when the selector equals 2.
 *
 * The target's 4-byte section-alignment tail is produced by one layout pad.
 */

typedef struct {
    unsigned char before_kind[0x20];
    int kind;                              /* offset 0x20 */
    unsigned char between[0xd4 - 0x24];
    int payload;                           /* offset 0xd4 */
} inner_state;

typedef struct {
    unsigned char before_inner[0xac];
    inner_state *inner;                    /* offset 0xac */
} owner_state;

void t_2f538(owner_state *owner)
{
    inner_state *inner = owner->inner;

    if (inner->kind == 2)
        inner->payload = 0;
}

__asm__(".align 4");
