#include "../decomp.h"

/* sets an init flag, then registers a game handler callback */
GAME_FN(0x41ce40, CDECLCALL, uint32_t, CardViews_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
