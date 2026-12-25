#include "../decomp.h"

/* registers a callback after setting a one-time initialization flag */
GAME_FN(0x5c0040, CDECLCALL, uint32_t, sub_5c0040, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    uint8_t al = 1;

    if ((al & cl) == 0) {
        cl |= al;
        GAME_VAR(uint8_t, StaticInit_Guard) = cl;
    }

    return CALL(sub_5c387c, 0x4481f0);
}
