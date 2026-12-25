#include "../decomp.h"

/* one-time init: sets flag bit 0 and registers a callback with the game */
GAME_FN(0x443430, CDECLCALL, uint32_t, sub_443430, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = cl | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
