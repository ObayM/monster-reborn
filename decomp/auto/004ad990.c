#include "../decomp.h"

/* one-time guard for the blitter's static data: set the flag and register the do-nothing cleanup */
GAME_FN(0x4ad990, CDECLCALL, uint32_t, Blit_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
