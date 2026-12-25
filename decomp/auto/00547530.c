#include "../decomp.h"

/* one-time callback registration: sets init flag bit 0 and registers function pointer Static_DoNothing */
GAME_FN(0x547530, CDECLCALL, uint32_t, BlitClip_StaticInit1, (void)) {
    uint8_t b = StaticInit_Guard;
    if ((b & 1) == 0) {
        StaticInit_Guard = (uint8_t)(b | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
