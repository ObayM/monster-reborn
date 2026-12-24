#include "../decomp.h"

/* set bit 0 of the global flag byte if clear, then register a callback function */
GAME_FN(0x458e10, CDECLCALL, uint32_t, sub_458e10, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flag | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
