#include "../decomp.h"

/* registers a callback once, guarded by a "done" flag bit */
GAME_FN(0x479fe0, CDECLCALL, uint32_t, TextKeys_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 0x1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 0x1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
