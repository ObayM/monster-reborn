#include "../decomp.h"

/* sets a one-time flag, then registers a callback */
GAME_FN(0x4a82c0, CDECLCALL, uint32_t, Display_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
