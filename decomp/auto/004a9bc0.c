#include "../decomp.h"

/* one-time init: sets the guard byte and registers a do-nothing cleanup */
GAME_FN(0x4a9bc0, CDECLCALL, uint32_t, Surface_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
