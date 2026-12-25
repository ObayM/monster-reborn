#include "../decomp.h"

/* sets a one-time init flag, then registers the do-nothing cleanup with atexit */
GAME_FN(0x417fc0, CDECLCALL, uint32_t, BustUpScreen_StaticInit, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
