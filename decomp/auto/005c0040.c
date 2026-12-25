#include "../decomp.h"

/* registers a callback after setting a one-time initialization flag */
GAME_FN(0x5c0040, CDECLCALL, uint32_t, Audio_StaticInit2, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;

    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }

    return CALL(Exit_Register, AT_Static_DoNothing);
}
