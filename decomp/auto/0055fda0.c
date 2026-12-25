#include "../decomp.h"

/* sets bit 0 of a global byte, then calls Exit_Register with Static_DoNothing */
GAME_FN(0x55fda0, CDECLCALL, uint32_t, Tree_StaticInit5, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
