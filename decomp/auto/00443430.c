#include "../decomp.h"

/* one-time init: sets flag bit 0 and registers a callback with the game */
GAME_FN(0x443430, CDECLCALL, uint32_t, NetPeer_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
