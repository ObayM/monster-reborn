#include "../decomp.h"

/* one-time init: sets a flag byte and registers a function */
GAME_FN(0x493690, CDECLCALL, uint32_t, WinApp_StaticInit1, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
