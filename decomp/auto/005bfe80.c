#include "../decomp.h"

/* marks a one-time init flag, then registers/calls the routine at Static_DoNothing via Exit_Register */
GAME_FN(0x5bfe80, CDECLCALL, uint32_t, DuelDialog_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((uint8_t)(al & cl) == 0) {
        StaticInit_Guard = (uint8_t)(cl | al);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
