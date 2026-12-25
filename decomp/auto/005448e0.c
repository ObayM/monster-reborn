#include "../decomp.h"

/* one-time init guard: sets bit 0 of a flag, then registers a callback with Exit_Register */
GAME_FN(0x5448e0, CDECLCALL, uint32_t, Font_StaticInit1, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0)
        StaticInit_Guard = guard | 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
