#include "../decomp.h"

/* sets a one-time flag byte and invokes Exit_Register with Static_DoNothing */
GAME_FN(0x545920, CDECLCALL, int32_t, Pace_StaticInit3, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        cl |= 1;
        StaticInit_Guard = cl;
    }
    return (int32_t)CALL(Exit_Register, AT_Static_DoNothing);
}
