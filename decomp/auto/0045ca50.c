#include "../decomp.h"

/* sets a one-time init flag and registers a callback */
GAME_FN(0x45ca50, CDECLCALL, uint32_t, sub_45ca50,
        (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
