#include "../decomp.h"

GAME_FN(0x548f10, CDECLCALL, uint32_t, Pad_StaticInit2, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        v = (uint8_t)(v | 1);
        StaticInit_Guard = v;
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
