#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x493f00, CDECLCALL, uint32_t, ThreadObject_StaticInit1, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
