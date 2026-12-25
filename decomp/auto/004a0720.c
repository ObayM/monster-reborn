#include "../decomp.h"

/* sets a lazy-init flag and registers a callback */
GAME_FN(0x4a0720, CDECLCALL, uint32_t, Canvas_StaticInit5, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
