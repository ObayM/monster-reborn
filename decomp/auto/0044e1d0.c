#include "../decomp.h"

/* one-time init: sets flag bit and registers callback Static_DoNothing with Exit_Register */
GAME_FN(0x44e1d0, CDECLCALL, uint32_t, TextInput_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
