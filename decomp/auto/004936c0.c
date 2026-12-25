#include "../decomp.h"

/* sets a one-time flag, then passes callback 0x4481f0 to 0x5c387c */
GAME_FN(0x4936c0, CDECLCALL, uint32_t, sub_4936c0, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
