#include "../decomp.h"

/* sets a one-time flag and registers callback Static_DoNothing via Exit_Register */
GAME_FN(0x4920f0, CDECLCALL, uint32_t, PcmReader_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        StaticInit_Guard = (uint8_t)(cl | al);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
