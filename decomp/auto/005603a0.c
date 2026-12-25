#include "../decomp.h"

GAME_FN(0x5603a0, CDECLCALL, uint32_t, StaticInit_5603a0, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        flag |= 1;
        GAME_VAR(uint8_t, StaticInit_Guard) = flag;
    }
    return CALL(sub_5c387c, (uint32_t)0x4481f0);
}
