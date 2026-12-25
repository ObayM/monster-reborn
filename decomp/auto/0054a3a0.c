#include "../decomp.h"

/* marks a one-time init flag and calls a registration function with a callback pointer */
GAME_FN(0x54a3a0, THISCALL, uint32_t, sub_54a3a0, (void *self)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if (!(cl & 1)) {
        cl |= 1;
        GAME_VAR(uint8_t, StaticInit_Guard) = cl;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
