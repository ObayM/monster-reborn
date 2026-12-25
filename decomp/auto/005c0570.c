#include "../decomp.h"

/* sets a global flag if unset, then invokes a registration routine with callback Static_DoNothing */
GAME_FN(0x5c0570, CDECLCALL, uint32_t, Sfx_StaticInit2, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl = (uint8_t)(cl | al);
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
