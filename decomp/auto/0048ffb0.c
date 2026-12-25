#include "../decomp.h"

/* registers a one-time callback with the game */
GAME_FN(0x48ffb0, CDECLCALL, uint32_t, StreamBuffer_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
