#include "../decomp.h"

/* registers a one-time callback with the game */
GAME_FN(0x48ffb0, CDECLCALL, uint32_t, sub_48ffb0, (void)) {
    if ((GAME_VAR(uint8_t, StaticInit_Guard) & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) |= 1;
    }
    return CALL(sub_5c387c, (uint32_t)0x4481f0);
}
