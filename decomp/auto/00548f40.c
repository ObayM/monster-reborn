#include "../decomp.h"

/* sets an "initialized" flag bit and registers a callback with the timer/scheduler */
GAME_FN(0x548f40, CDECLCALL, uint32_t, sub_548f40, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flag | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
