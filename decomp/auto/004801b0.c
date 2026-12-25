#include "../decomp.h"

/* registers a handler once via a game callback registration function */
GAME_FN(0x4801b0, CDECLCALL, uint32_t, sub_4801b0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl & ~(uint8_t)1 | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
