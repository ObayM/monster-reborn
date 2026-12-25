#include "../decomp.h"

/* sets a one-time flag, then does what comes after it at 0x461470 */
GAME_FN(0x461450, CDECLCALL, uint32_t, sub_461450, (void)) {
    if (!(GAME_VAR(uint8_t, StaticInit_Guard) & 1)) GAME_VAR(uint8_t, StaticInit_Guard) |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(sub_461470);
}
