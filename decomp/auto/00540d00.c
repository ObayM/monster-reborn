#include "../decomp.h"

/* sets a one-time init flag, then runs a registered callback initializer */
GAME_FN(0x540d00, CDECLCALL, uint32_t, sub_540d00, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, (uint32_t)0x4481f0);
}
