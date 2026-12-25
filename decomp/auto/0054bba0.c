#include "../decomp.h"

/* registers a callback once via a global one-time flag */
GAME_FN(0x54bba0, THISCALL, uint32_t, sub_54bba0, (uint32_t self)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
