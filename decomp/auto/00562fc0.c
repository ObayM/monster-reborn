#include "../decomp.h"

GAME_FN(0x562fc0, CDECLCALL, uint32_t, TextImage_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
