#include "../decomp.h"

GAME_FN(0x45cdd0, CDECLCALL, uint32_t, sub_45cdd0, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = v | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
