#include "../decomp.h"

/* sets the one-time init flag, then registers Static_DoNothing with atexit */
GAME_FN(0x54d6e0, CDECLCALL, uint32_t, SurfaceFactory_StaticInit2, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
