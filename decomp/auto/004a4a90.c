#include "../decomp.h"

/* Sets a one-time flag and registers the callback at Static_DoNothing through Exit_Register. */
GAME_FN(0x4a4a90, CDECLCALL, uint32_t, Canvas_StaticInit6, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
