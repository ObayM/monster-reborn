#include "../decomp.h"

/* one-time init flag then registers callback Static_DoNothing */
GAME_FN(0x547720, CDECLCALL, uint32_t, Tween_StaticInit1, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
