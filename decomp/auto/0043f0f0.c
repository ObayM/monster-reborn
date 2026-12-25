#include "../decomp.h"

/* sets an initialization flag once and registers a callback */
GAME_FN(0x43f0f0, CDECLCALL, uint32_t, OkDialog_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
