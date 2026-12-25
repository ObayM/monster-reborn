#include "../decomp.h"

/* Sets an initialization flag and registers a callback. */
GAME_FN(0x413a60, CDECLCALL, uint32_t, sub_413a60, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = flags | 1;
    }
    return CALL(sub_5c387c, (uint32_t)0x4481f0);
}
