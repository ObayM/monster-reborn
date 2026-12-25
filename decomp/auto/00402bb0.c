#include "../decomp.h"

/* registers a callback once via a one-time flag, then returns the registration call's result */
GAME_FN(0x402bb0, CDECLCALL, uint32_t, Reaction_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
