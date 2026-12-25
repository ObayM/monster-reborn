#include "../decomp.h"

/* sets a one-time flag, then registers Static_DoNothing via Exit_Register */
GAME_FN(0x487e40, CDECLCALL, uint32_t, PlaceMarks_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
