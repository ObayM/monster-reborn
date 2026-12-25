#include "../decomp.h"

/* sets a one-time flag byte and invokes Exit_Register with Static_DoNothing */
GAME_FN(0x545920, CDECLCALL, int32_t, Pace_StaticInit3, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return (int32_t)CALL(Exit_Register, AT_Static_DoNothing);
}
