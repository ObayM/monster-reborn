#include "../decomp.h"

/* registers a handler once via a game callback registration function */
GAME_FN(0x4801b0, CDECLCALL, uint32_t, sub_4801b0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(cl & ~(uint8_t)1 | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
