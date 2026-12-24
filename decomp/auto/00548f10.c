#include "../decomp.h"

GAME_FN(0x548f10, CDECLCALL, uint32_t, sub_548f10, (void)) {
    uint8_t v = GAME_VAR(uint8_t, 0xa585a8);
    if ((v & 1) == 0) {
        v = (uint8_t)(v | 1);
        GAME_VAR(uint8_t, 0xa585a8) = v;
    }
    return CALL_CDECL(0x5c387c, (uint32_t)0x4481f0);
}
