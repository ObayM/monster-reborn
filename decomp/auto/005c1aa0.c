#include "../decomp.h"

/* sets a one-time flag and calls game function Exit_Register with Static_DoNothing */
GAME_FN(0x5c1aa0, CDECLCALL, uint32_t, Music_StaticInit2, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
