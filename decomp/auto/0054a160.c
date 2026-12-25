#include "../decomp.h"

/* sets a one-time init flag and registers a function with the caller at Exit_Register */
GAME_FN(0x54a160, CDECLCALL, uint32_t, Memory_StaticInit2, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
