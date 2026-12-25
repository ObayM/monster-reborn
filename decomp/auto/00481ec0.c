#include "../decomp.h"

/* the layout class's one-time init: sets the guard and registers a do-nothing exit handler */
GAME_FN(0x481EC0, THISCALL, uint32_t, Layout_StaticInit, (void *self)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
