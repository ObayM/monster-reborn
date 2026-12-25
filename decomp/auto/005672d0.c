#include "../decomp.h"

GAME_FN(0x5672d0, CDECLCALL, uint32_t, Window_StaticInit, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
