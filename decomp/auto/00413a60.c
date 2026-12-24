#include "../decomp.h"

/* Sets an initialization flag and registers a callback. */
GAME_FN(0x413a60, CDECLCALL, uint32_t, sub_413a60, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flags | 1;
    }
    return CALL_CDECL(0x5c387c, (uint32_t)0x4481f0);
}
