#include "../decomp.h"

/* sets a one-time init flag then registers a function pointer for later teardown/cleanup */
GAME_FN(0x54b340, CDECLCALL, uint32_t, sub_54b340, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = v | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
