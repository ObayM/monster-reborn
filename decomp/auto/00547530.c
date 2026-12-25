#include "../decomp.h"

/* one-time init: sets the guard's low bit and registers Static_DoNothing as an exit callback */
GAME_FN(0x547530, CDECLCALL, uint32_t, BlitClip_StaticInit1, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
