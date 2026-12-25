#include "../decomp.h"

/* sets a one-time init flag and registers an init callback */
GAME_FN(0x544560, CDECLCALL, uint32_t, sub_544560, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        cl |= 1;
        GAME_VAR(uint8_t, StaticInit_Guard) = cl;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
