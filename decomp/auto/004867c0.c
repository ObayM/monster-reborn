#include "../decomp.h"

/* sets a one-time flag, then does what comes after it at 0x4867e0 */
GAME_FN(0x4867c0, CDECLCALL, uint32_t, sub_4867c0, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(sub_4867e0);
}
