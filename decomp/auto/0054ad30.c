#include "../decomp.h"

/* sets bit 0 of a global flag once, then registers callback Static_DoNothing via Exit_Register */
GAME_FN(0x54ad30, CDECLCALL, uint32_t, Tree_StaticInit2, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        StaticInit_Guard = flag;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
