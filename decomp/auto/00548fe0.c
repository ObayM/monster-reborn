#include "../decomp.h"

/* sets a one-time flag byte, then registers a callback/initializer */
GAME_FN(0x548fe0, CDECLCALL, uint32_t, sub_548fe0, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
