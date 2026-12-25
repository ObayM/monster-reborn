#include "../decomp.h"

GAME_FN(0x564ed0, CDECLCALL, uint32_t, StaticInit_564ed0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        cl |= 1;
        GAME_VAR(uint8_t, StaticInit_Guard) = cl;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
