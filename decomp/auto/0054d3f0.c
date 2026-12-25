#include "../decomp.h"

/* the usual one-time init: sets the guard bit and registers a no-op cleanup */
GAME_FN(0x54d3f0, CDECLCALL, uint32_t, Movie_StaticInit3, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
