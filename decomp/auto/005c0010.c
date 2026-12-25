#include "../decomp.h"

/* registers a callback once via a one-time flag and forwards to Exit_Register */
GAME_FN(0x5c0010, CDECLCALL, uint32_t, Audio_StaticInit1, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
