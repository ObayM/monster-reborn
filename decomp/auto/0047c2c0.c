#include "../decomp.h"

/* static-init guard: marks StaticInit_Guard as done, then registers the do-nothing exit callback */
GAME_FN(0x47c2c0, CDECLCALL, uint32_t, LifeDisplay_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
