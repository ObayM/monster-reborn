#include "../decomp.h"

/* registers a shutdown callback exactly once via a static guard flag */
GAME_FN(0x51e760, CDECLCALL, uint32_t, Polygon_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
