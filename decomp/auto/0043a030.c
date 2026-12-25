#include "../decomp.h"

/* one-time init: sets a global flag bit and registers a callback */
GAME_FN(0x43a030, CDECLCALL, uint32_t, DuelList_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
