#include "../decomp.h"

/* one-time init: sets a flag byte and registers a function */
GAME_FN(0x493690, CDECLCALL, uint32_t, sub_493690, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
