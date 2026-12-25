#include "../decomp.h"

/* set bit 0 of the global flag byte if clear, then register a callback function */
GAME_FN(0x458e10, CDECLCALL, uint32_t, Ending_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
