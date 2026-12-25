#include "../decomp.h"

/* sets a global initialization flag and registers a callback */
GAME_FN(0x55D830, THISCALL, uint32_t, StaticInit_RegisterCallback, (void *self)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
