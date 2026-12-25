#include "../decomp.h"

GAME_FN(0x564f00, CDECLCALL, uint32_t, StaticInit_564f00, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    uint8_t al = 1;
    if ((cl & al) == 0) {
        cl |= al;
        GAME_VAR(uint8_t, StaticInit_Guard) = cl;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
