#include "../decomp.h"

/* registers a callback once via a one-time flag, then returns the registration call's result */
GAME_FN(0x402bb0, CDECLCALL, uint32_t, sub_402bb0, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, (uint32_t)0x4481f0);
}
