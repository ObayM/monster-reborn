#include "../decomp.h"

/* sets an init flag, then registers a game handler callback */
GAME_FN(0x41ce40, CDECLCALL, uint32_t, CardViews_StaticInit, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
