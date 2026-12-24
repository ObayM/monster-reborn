#include "../decomp.h"

/* one-time initialization flag, then registers a callback */
GAME_FN(0x4954a0, CDECLCALL, uint32_t, sub_4954a0, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flags | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
