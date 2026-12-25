#include "../decomp.h"

/* one-time init: sets bit 0 of a flag byte and registers callback Static_DoNothing */
GAME_FN(0x54a160, CDECLCALL, uint32_t, Memory_StaticInit2, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
