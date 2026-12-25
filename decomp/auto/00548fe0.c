#include "../decomp.h"

/* sets a one-time flag byte, then registers a callback/initializer */
GAME_FN(0x548fe0, CDECLCALL, uint32_t, Pad_StaticInit4, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        guard = guard + 1;
        StaticInit_Guard = guard;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
