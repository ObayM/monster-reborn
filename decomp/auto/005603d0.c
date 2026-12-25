#include "../decomp.h"

GAME_FN(0x5603d0, CDECLCALL, uint32_t, StaticInit_5603d0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((1 & cl) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
