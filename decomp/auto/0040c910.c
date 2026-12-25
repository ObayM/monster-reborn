#include "../decomp.h"

/* one-time initializer: sets bit 0 of a global flag, then registers/calls a handler via Exit_Register */
GAME_FN(0x40c910, CDECLCALL, uint32_t, Selection_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        flag = (uint8_t)(flag | 1);
        StaticInit_Guard = flag;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
