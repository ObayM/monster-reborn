#include "../decomp.h"

/* sets bit 0 of a global flag and registers a callback via 0x5c387c */
GAME_FN(0x4ad990, CDECLCALL, uint32_t, sub_4ad990, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    uint8_t al = 1;
    if ((al & cl) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = cl | al;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
