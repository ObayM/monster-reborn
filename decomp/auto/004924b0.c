#include "../decomp.h"

/* sets a one-time init flag, then registers the callback Static_DoNothing with Exit_Register */
GAME_FN(0x4924b0, CDECLCALL, uint32_t, PcmReader_StaticInitExit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
