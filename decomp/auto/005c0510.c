#include "../decomp.h"

/* marks a one-time init flag and registers a callback with the scheduler */
GAME_FN(0x5c0510, CDECLCALL, uint32_t, Sfx_StaticInit1, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
