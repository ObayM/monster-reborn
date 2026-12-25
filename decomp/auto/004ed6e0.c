#include "../decomp.h"

/* one-time flag set, then invoke Exit_Register with the function pointer Static_DoNothing */
GAME_FN(0x4ed6e0, CDECLCALL, uint32_t, Palette_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl = (uint8_t)(cl | al);
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
