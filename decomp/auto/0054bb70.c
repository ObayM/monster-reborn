#include "../decomp.h"

/* sets a one-time init flag, then registers callback Static_DoNothing */
GAME_FN(0x54bb70, CDECLCALL, uint32_t, MovieRef_StaticInit4, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
