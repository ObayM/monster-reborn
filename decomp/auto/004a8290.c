#include "../decomp.h"

/* runs once, then registers a callback */
GAME_FN(0x4a8290, CDECLCALL, uint32_t, Clipper_StaticInit, (void)) {
    uint8_t done = StaticInit_Guard;
    if ((done & 1) == 0) {
        StaticInit_Guard = (uint8_t)(done | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
