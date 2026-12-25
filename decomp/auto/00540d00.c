#include "../decomp.h"

/* sets a one-time init flag, then runs a registered callback initializer */
GAME_FN(0x540d00, CDECLCALL, uint32_t, Polygon_StaticInit2, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
