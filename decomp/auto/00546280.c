#include "../decomp.h"

/* sets a one-time flag and registers callback Static_DoNothing, then invokes Exit_Register */
GAME_FN(0x546280, CDECLCALL, uint32_t, Picture_StaticInit1, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
