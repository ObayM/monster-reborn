#include "../decomp.h"

/* sets a one-time init flag, then registers a callback */
GAME_FN(0x540cd0, CDECLCALL, uint32_t, Polygon_StaticInit1, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
