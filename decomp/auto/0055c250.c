#include "../decomp.h"

/* marks a one-time setup flag and forwards a callback registration to Exit_Register */
GAME_FN(0x55c250, CDECLCALL, uint32_t, Slide_StaticInit1, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
