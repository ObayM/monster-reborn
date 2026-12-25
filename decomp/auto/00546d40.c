#include "../decomp.h"

/* sets a one-time init flag, then invokes the callback registrar with a function pointer */
GAME_FN(0x546d40, CDECLCALL, uint32_t, Picture_StaticInit2, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
