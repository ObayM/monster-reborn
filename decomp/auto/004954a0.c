#include "../decomp.h"

/* one-time initialization flag, then registers a callback */
GAME_FN(0x4954a0, CDECLCALL, uint32_t, sub_4954a0, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
