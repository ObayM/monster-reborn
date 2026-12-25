#include "../decomp.h"

/* marks a one-time init flag, then registers/calls the routine at 0x4481f0 via 0x5c387c */
GAME_FN(0x5bfe80, CDECLCALL, uint32_t, sub_5bfe80, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    uint8_t al = 1;
    if ((uint8_t)(al & cl) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl | al);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
