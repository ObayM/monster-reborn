#include "../decomp.h"

/* sets bit 0 of a global flag byte once and registers a callback */
GAME_FN(0x5c1a70, CDECLCALL, uint32_t, Music_StaticInit1, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
