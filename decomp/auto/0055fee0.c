#include "../decomp.h"

/* sets a one-time flag and registers a callback */
GAME_FN(0x55fee0, CDECLCALL, uint32_t, Sound_StaticInit2, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = v | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
