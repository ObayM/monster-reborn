#include "../decomp.h"

GAME_FN(0x564830, CDECLCALL, uint32_t, Text_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
