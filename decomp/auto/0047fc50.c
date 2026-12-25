#include "../decomp.h"

/* sets an initialization flag, then registers a callback */
GAME_FN(0x47fc50, CDECLCALL, uint32_t, PointerGlide_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
