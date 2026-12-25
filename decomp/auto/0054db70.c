#include "../decomp.h"

/* sets a one-time init flag and registers a callback */
GAME_FN(0x54db70, CDECLCALL, uint32_t, SurfaceFactory_StaticInit3, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
