#include "../decomp.h"

/* sets an init flag and registers a callback */
GAME_FN(0x54d670, CDECLCALL, uint32_t, sub_54d670, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flags | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
