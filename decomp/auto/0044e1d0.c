#include "../decomp.h"

/* one-time init: sets flag bit and registers callback 0x4481f0 with 0x5c387c */
GAME_FN(0x44e1d0, CDECLCALL, uint32_t, sub_44e1d0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
