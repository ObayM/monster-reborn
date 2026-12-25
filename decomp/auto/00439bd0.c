#include "../decomp.h"

/* registers a callback once, guarded by a one-time flag */
GAME_FN(0x439bd0, CDECLCALL, uint32_t, InitCallback_439bd0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((1 & cl) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
