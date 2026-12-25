#include "../decomp.h"

/* one-time init: sets a flag then registers callback Static_DoNothing with Exit_Register */
GAME_FN(0x545670, CDECLCALL, uint32_t, Pace_StaticInit1, (void)) {
    uint8_t f = StaticInit_Guard;
    if ((f & 1) == 0) {
        StaticInit_Guard = (uint8_t)(f | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
