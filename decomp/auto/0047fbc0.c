#include "../decomp.h"

/* sets an initialization flag and registers a callback with the game runtime */
GAME_FN(0x47fbc0, CDECLCALL, uint32_t, sub_47fbc0, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flags | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
