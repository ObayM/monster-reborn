#include "../decomp.h"

/* sets a lazy-init flag and registers a callback */
GAME_FN(0x4a0720, CDECLCALL, uint32_t, sub_4a0720, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flags | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
