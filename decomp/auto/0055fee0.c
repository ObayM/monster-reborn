#include "../decomp.h"

/* sets a one-time flag and registers a callback */
GAME_FN(0x55fee0, CDECLCALL, uint32_t, sub_55fee0, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = v | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
