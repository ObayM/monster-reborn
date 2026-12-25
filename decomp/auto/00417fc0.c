#include "../decomp.h"

/* sets a one-time init flag, then invokes the cdecl registration routine at Exit_Register */
GAME_FN(0x417fc0, CDECLCALL, uint32_t, BustUpScreen_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
