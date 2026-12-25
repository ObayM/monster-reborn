#include "../decomp.h"

/* one-time initialization flag plus registration call */
GAME_FN(0x5475e0, CDECLCALL, uint32_t, BlitClip_StaticInit4, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        StaticInit_Guard = cl | al;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
