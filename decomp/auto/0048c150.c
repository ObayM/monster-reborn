#include "../decomp.h"

/* sets a one-time initialization flag, then registers a callback */
GAME_FN(0x48c150, CDECLCALL, uint32_t, TitleScreen_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
