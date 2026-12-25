#include "../decomp.h"

GAME_FN(0x564f30, CDECLCALL, uint32_t, TextSprite_StaticInit3, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
