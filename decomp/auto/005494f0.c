#include "../decomp.h"

/* sets a one-time init flag and registers callback 0x4481f0 with 0x5c387c */
GAME_FN(0x5494f0, CDECLCALL, uint32_t, sub_5494f0, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
