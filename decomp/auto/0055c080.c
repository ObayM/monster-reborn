#include "../decomp.h"

/* marks a global as initialized once and registers a callback */
GAME_FN(0x55c080, CDECLCALL, uint32_t, Random_StaticInit1, (void)) {
    uint8_t cl = StaticInit_Guard;
    const uint8_t al = 1;
    if ((cl & al) == 0) {
        cl = (uint8_t)(cl | al);
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
