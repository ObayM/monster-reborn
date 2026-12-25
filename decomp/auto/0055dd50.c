#include "../decomp.h"

/* sets a one-time-init flag and registers a callback */
GAME_FN(0x55dd50, CDECLCALL, uint32_t, Mutex_StaticInit3, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
