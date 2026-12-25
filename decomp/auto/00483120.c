#include "../decomp.h"

/* registers a handler with the game's function-registry system, guarding the one-time init flag */
GAME_FN(0x483120, CDECLCALL, uint32_t, sub_483120, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
