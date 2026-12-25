#include "../decomp.h"

/* Sets a one-time flag and registers the callback at 0x4481f0 through 0x5c387c. */
GAME_FN(0x4a4a90, CDECLCALL, uint32_t, RegisterCallback_4a4a90, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
