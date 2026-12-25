#include "../decomp.h"

/* marks the one-time setup flag and registers the empty exit callback */
GAME_FN(0x55C2B0, THISCALL, uint32_t, Slide_StaticInit3, (uint32_t self)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
