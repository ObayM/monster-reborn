#include "../decomp.h"

/* one-time initialization flag plus registration call */
GAME_FN(0x5475e0, CDECLCALL, uint32_t, sub_5475e0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    uint8_t al = 1;
    if ((al & cl) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = cl | al;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
