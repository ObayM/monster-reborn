#include "../decomp.h"

/* one-time init: sets a flag bit and registers a callback */
GAME_FN(0x55d860, CDECLCALL, uint32_t, Vector_StaticInit2, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
