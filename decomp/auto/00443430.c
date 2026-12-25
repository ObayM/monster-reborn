#include "../decomp.h"

/* one-time init: sets flag bit 0 and registers a callback with the game */
GAME_FN(0x443430, CDECLCALL, uint32_t, NetPeer_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
