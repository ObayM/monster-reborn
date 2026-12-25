#include "../decomp.h"

/* sets the one-time flag at StaticInit_Guard and registers callback 0x4481f0 */
GAME_FN(0x55C2B0, THISCALL, uint32_t, sub_55c2b0, (uint32_t self)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, 0x4481F0);
}
