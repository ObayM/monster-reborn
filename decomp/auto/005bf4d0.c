#include "../decomp.h"

/* sets a one-shot flag byte, then registers 0x4481f0 via sub_5c387c */
GAME_FN(0x5bf4d0, CDECLCALL, uint32_t, sub_5bf4d0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((1 & cl) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = cl | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
