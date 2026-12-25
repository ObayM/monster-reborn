#include "../decomp.h"

/* registers a one-time startup handler with the engine */
GAME_FN(0x494040, CDECLCALL, uint32_t, PumpTasks_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
