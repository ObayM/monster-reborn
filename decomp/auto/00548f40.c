#include "../decomp.h"

/* One-time init: set the guard bit and register a no-op exit callback. */
GAME_FN(0x548f40, CDECLCALL, uint32_t, Pad_StaticInit3, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = (uint8_t)(guard | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
