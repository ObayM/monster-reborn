#include "../decomp.h"

GAME_FN(0x564ed0, CDECLCALL, uint32_t, TextSprite_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        cl |= 1;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
