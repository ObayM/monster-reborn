#include "../decomp.h"

GAME_FN(0x564f00, CDECLCALL, uint32_t, TextSprite_StaticInit2, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((cl & al) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
