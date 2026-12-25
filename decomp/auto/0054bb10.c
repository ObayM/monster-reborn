#include "../decomp.h"

/* one-time initialization flag setup, then registers callback Static_DoNothing */
GAME_FN(0x54bb10, CDECLCALL, uint32_t, MovieRef_StaticInit2, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
