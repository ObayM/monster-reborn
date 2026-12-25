#include "../decomp.h"

/* one-time init: sets a "registered" flag byte, then registers callback Static_DoNothing */
GAME_FN(0x493f80, CDECLCALL, uint32_t, ThreadObject_StaticInit2, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        v |= 1;
        StaticInit_Guard = v;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
