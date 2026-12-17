/* Readable reconstruction of row 0x35568 (32-byte .text slice).
 *
 * The original sets a long field at offset 0x1bc of a state struct to
 * 0x1aecc, then calls a helper with (state, value) in cdecl order.
 */
struct g_state {
    char pad[0x1bc];
    long marker;              /* offset 0x1bc */
};

extern void g_1add0(struct g_state *state, long value);

void t_35568(struct g_state *state, long value)
{
    state->marker = 0x1aecc;
    g_1add0(state, value);
}
