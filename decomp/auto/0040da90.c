#include "../decomp.h"

/* Marks the module initialized and registers a callback with the runtime */
GAME_FN(0x40da90, CDECLCALL, uint32_t, sub_40da90, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flags | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
