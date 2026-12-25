#include "../decomp.h"

GAME_FN(0x41a7d0, CDECLCALL, uint32_t, CardInfo_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 0x1) == 0) {
        StaticInit_Guard = cl | 0x1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
