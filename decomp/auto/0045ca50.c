#include "../decomp.h"

/* sets a one-time init flag and registers a callback */
GAME_FN(0x45ca50, CDECLCALL, uint32_t, Registry_StaticInit,
        (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
