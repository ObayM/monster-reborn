#include "../decomp.h"

/* sets a one-time init flag and registers a function pointer with the game's callback installer */
GAME_FN(0x481EC0, THISCALL, uint32_t, Layout_StaticInit, (void *self)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
