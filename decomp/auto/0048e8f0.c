#include "../decomp.h"

/* sets a one-time flag and registers a callback */
GAME_FN(0x48e8f0, CDECLCALL, uint32_t, Module_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
