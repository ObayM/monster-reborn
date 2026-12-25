#include "../decomp.h"

/* sets an "initialized" flag bit and registers a callback with the timer/scheduler */
GAME_FN(0x548f40, CDECLCALL, uint32_t, Pad_StaticInit3, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
