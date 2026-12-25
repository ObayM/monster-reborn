#include "../decomp.h"

/* one-time setup: sets a flag and registers the callback at Static_DoNothing */
GAME_FN(0x5475b0, CDECLCALL, uint32_t, BlitClip_StaticInit3, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
