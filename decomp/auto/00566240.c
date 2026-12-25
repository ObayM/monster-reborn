#include "../decomp.h"

GAME_FN(0x566240, CDECLCALL, uint32_t, StaticInit_566240, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    uint8_t al = 1;
    if ((uint8_t)(al & cl) == 0) {
        cl = (uint8_t)(cl | al);
        GAME_VAR(uint8_t, StaticInit_Guard) = cl;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
