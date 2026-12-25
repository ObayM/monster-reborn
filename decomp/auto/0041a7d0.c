#include "../decomp.h"

GAME_FN(0x41a7d0, CDECLCALL, uint32_t, sub_41a7d0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 0x1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = cl | 0x1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
