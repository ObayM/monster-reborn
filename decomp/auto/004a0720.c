#include "../decomp.h"

/* sets a lazy-init flag and registers a callback */
GAME_FN(0x4a0720, CDECLCALL, uint32_t, sub_4a0720, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
