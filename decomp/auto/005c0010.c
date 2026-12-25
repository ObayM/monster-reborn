#include "../decomp.h"

/* registers a callback once via a one-time flag and forwards to sub_5c387c */
GAME_FN(0x5c0010, CDECLCALL, uint32_t, sub_5c0010, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
