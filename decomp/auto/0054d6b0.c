#include "../decomp.h"

/* ensures the one-time flag at StaticInit_Guard is set, then registers the handler Static_DoNothing */
GAME_FN(0x54d6b0, CDECLCALL, uint32_t, SurfaceFactory_StaticInit1, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = v | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
