#include "../decomp.h"

/* registers a callback once, guarded by a global flag */
GAME_FN(0x41ff20, CDECLCALL, uint32_t, RegisterCallbackOnce_41ff20, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
