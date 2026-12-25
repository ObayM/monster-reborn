#include "../decomp.h"

/* sets a one-time-init flag and registers a callback */
GAME_FN(0x55dd50, CDECLCALL, uint32_t, sub_55dd50, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
