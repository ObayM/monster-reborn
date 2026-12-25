#include "../decomp.h"

/* sets the one-time flag at StaticInit_Guard and registers callback Static_DoNothing */
GAME_FN(0x55C2B0, THISCALL, uint32_t, Slide_StaticInit3, (uint32_t self)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
