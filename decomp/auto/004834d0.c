#include "../decomp.h"

/* sets a one-time flag and registers callback 0x4481f0 */
GAME_FN(0x4834d0, CDECLCALL, uint32_t, sub_4834d0_ADDR, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        flags |= 1;
        GAME_VAR(uint8_t, 0xa585a8) = flags;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
