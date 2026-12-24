#include "../decomp.h"

/* Sets a one-time flag and registers the callback at 0x4481f0 through 0x5c387c. */
GAME_FN(0x4a4a90, CDECLCALL, uint32_t, RegisterCallback_4a4a90, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flags | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
