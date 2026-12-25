#include "../decomp.h"

/* registers a callback once via a global one-time flag */
GAME_FN(0x54bba0, THISCALL, uint32_t, MovieRef_StaticInit5, (uint32_t self)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
