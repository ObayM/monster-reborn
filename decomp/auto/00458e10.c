#include "../decomp.h"

/* set bit 0 of the global flag byte if clear, then register a callback function */
GAME_FN(0x458e10, CDECLCALL, uint32_t, sub_458e10, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
