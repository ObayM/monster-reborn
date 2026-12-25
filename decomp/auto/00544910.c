#include "../decomp.h"

/* sets a one-time flag then invokes Exit_Register with function pointer Static_DoNothing */
GAME_FN(0x544910, CDECLCALL, uint32_t, Font_StaticInit2, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
