#include "../decomp.h"

/* sets a one-time init flag and registers a do-nothing exit callback */
GAME_FN(0x54db70, CDECLCALL, uint32_t, SurfaceFactory_StaticInit3, (void)) {
    uint8_t guard = StaticInit_Guard;
    if (!(guard & 1)) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
