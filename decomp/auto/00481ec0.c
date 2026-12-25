#include "../decomp.h"

/* sets a one-time init flag and registers a function pointer with the game's callback installer */
GAME_FN(0x481EC0, THISCALL, uint32_t, sub_481EC0, (void *self)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
