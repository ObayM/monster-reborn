#include "../decomp.h"

GAME_FN(0x5672d0, CDECLCALL, uint32_t, StaticInit_5672d0, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, (uint32_t)0x4481f0);
}
