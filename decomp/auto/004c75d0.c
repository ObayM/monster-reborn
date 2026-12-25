#include "../decomp.h"

/* registers a callback once, guarded by a global init flag */
GAME_FN(0x4c75d0, CDECLCALL, uint32_t, Pixel_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
