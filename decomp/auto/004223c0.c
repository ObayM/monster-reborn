#include "../decomp.h"

/* one-time registration of a callback */
GAME_FN(0x4223c0, CDECLCALL, uint32_t, LanGame_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        cl = (uint8_t)(cl | 1);
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
