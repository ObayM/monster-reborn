#include "../decomp.h"

GAME_FN(0x560400, CDECLCALL, uint32_t, StaticInit_560400, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flag | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
