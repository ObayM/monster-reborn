#include "../decomp.h"

/* sets a one-time init flag and registers a callback pointer */
GAME_FN(0x55d530, CDECLCALL, uint32_t, Vector_StaticInit1, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
