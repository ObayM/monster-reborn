#include "../decomp.h"

/* sets a one-time flag and registers callback 0x4481f0 via sub_5c387c */
GAME_FN(0x4920f0, CDECLCALL, uint32_t, sub_4920f0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    uint8_t al = 1;
    if ((al & cl) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl | al);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
