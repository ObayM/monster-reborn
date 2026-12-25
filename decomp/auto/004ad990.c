#include "../decomp.h"

/* sets bit 0 of a global flag and registers a callback via Exit_Register */
GAME_FN(0x4ad990, CDECLCALL, uint32_t, Blit_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        StaticInit_Guard = cl | al;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
