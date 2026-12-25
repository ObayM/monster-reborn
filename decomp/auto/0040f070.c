#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x40f070, CDECLCALL, uint32_t, OwnedPtr_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
