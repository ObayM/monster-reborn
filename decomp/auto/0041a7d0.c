#include "../decomp.h"

GAME_FN(0x41a7d0, CDECLCALL, uint32_t, CardInfo_StaticInit, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 0x1) == 0) {
        StaticInit_Guard = guard | 0x1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
