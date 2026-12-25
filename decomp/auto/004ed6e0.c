#include "../decomp.h"

/* one-time flag set, then invoke Exit_Register with the function pointer Static_DoNothing */
GAME_FN(0x4ed6e0, CDECLCALL, uint32_t, Palette_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
