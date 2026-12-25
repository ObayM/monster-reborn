#include "../decomp.h"

/* sets a one-time flag, then does what comes after it at 0x461470 */
GAME_FN(0x461450, CDECLCALL, uint32_t, sub_461450, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(sub_461470);
}
