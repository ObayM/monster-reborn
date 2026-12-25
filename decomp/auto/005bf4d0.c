#include "../decomp.h"

/* sets a one-shot flag byte, then registers Static_DoNothing via Exit_Register */
GAME_FN(0x5bf4d0, CDECLCALL, uint32_t, Pointer_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((1 & cl) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
