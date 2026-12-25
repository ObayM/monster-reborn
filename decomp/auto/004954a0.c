#include "../decomp.h"

/* one-time initialization flag, then registers a callback */
GAME_FN(0x4954a0, CDECLCALL, uint32_t, Canvas_StaticInit4, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
