#include "../decomp.h"

/* sets a one-time init flag, then registers a callback with the runtime */
GAME_FN(0x4a4fe0, CDECLCALL, uint32_t, FileFinder_StaticInit1, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
