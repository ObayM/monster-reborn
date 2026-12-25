#include "../decomp.h"

/* sets an init flag and registers a callback with the resource/loader subsystem */
GAME_FN(0x4591a0, CDECLCALL, uint32_t, TextLayout_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((1 & cl) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
