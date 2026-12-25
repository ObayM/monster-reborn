#include "../decomp.h"

/* one-time initialization flag plus registration call */
GAME_FN(0x5475e0, CDECLCALL, uint32_t, BlitClip_StaticInit4, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
