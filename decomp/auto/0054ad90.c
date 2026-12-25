#include "../decomp.h"

/* sets an init flag then calls Exit_Register with a fixed callback */
GAME_FN(0x54ad90, CDECLCALL, uint32_t, Tree_StaticInit4, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
