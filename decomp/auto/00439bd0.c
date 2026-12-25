#include "../decomp.h"

/* registers a callback once, guarded by a one-time flag */
GAME_FN(0x439bd0, CDECLCALL, uint32_t, Codec_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((1 & cl) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
