#include "../decomp.h"

/* one-time init guard, then register the do-nothing exit handler */
GAME_FN(0x566240, CDECLCALL, uint32_t, Timer_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
