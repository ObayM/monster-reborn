#include "../decomp.h"

/* sets a "done" flag once, then forwards a handler address to Exit_Register */
GAME_FN(0x486c70, CDECLCALL, uint32_t, ScrollBar_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
