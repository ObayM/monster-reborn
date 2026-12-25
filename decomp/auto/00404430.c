#include "../decomp.h"

/* ensures a one-shot init flag is set, then registers a callback */
GAME_FN(0x404430, CDECLCALL, uint32_t, Command_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
