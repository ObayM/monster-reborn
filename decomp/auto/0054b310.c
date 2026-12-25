#include "../decomp.h"

/* sets a one-time init flag byte, then registers callback 0x4481f0 via 0x5c387c */
GAME_FN(0x54b310, CDECLCALL, uint32_t, sub_54b310, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
