#include "../decomp.h"

/* registers a callback once, guarded by a global flag */
GAME_FN(0x41ff20, CDECLCALL, uint32_t, LanScreen_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
