#include "../decomp.h"

/* sets a one-time initialization flag and registers callback Static_DoNothing */
GAME_FN(0x55c410, CDECLCALL, int32_t, Slide_StaticInit4, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return (int32_t)CALL(Exit_Register, AT_Static_DoNothing);
}
