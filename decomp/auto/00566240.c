#include "../decomp.h"

GAME_FN(0x566240, CDECLCALL, uint32_t, Timer_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((uint8_t)(al & cl) == 0) {
        cl = (uint8_t)(cl | al);
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
