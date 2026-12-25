#include "../decomp.h"

/* registers a shutdown callback exactly once via a static guard flag */
GAME_FN(0x51e760, CDECLCALL, uint32_t, sub_51e760, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
