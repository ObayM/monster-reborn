#include "../decomp.h"

/* one-time registration that passes callback 0x4481f0 to 0x5c387c */
GAME_FN(0x494140, CDECLCALL, uint32_t, sub_494140, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
