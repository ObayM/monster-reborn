#include "../decomp.h"

/* sets a one-time init flag and registers an init callback */
GAME_FN(0x544560, CDECLCALL, uint32_t, WindowFinder_StaticInit1, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        cl |= 1;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
