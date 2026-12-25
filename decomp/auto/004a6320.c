#include "../decomp.h"

/* sets a one-shot init flag, then registers callback Static_DoNothing */
GAME_FN(0x4a6320, CDECLCALL, uint32_t, DirectInput_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
