#include "../decomp.h"

/* marks an initialization flag set and registers a callback */
GAME_FN(0x43e070, CDECLCALL, uint32_t, sub_43e070, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
