#include "../decomp.h"

/* one-time init: sets a flag then registers callback Static_DoNothing with Exit_Register */
GAME_FN(0x545670, CDECLCALL, uint32_t, Pace_StaticInit1, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
