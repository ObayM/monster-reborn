#include "../decomp.h"

/* sets a one-time init flag and registers a callback */
GAME_FN(0x54db70, CDECLCALL, uint32_t, sub_54db70, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = cl | 1;
    }
    return CALL(sub_5c387c, (uint32_t)0x4481f0);
}
