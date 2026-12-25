#include "../decomp.h"

/* registers a do-nothing exit callback, the way a static initializer would */
GAME_FN(0x480970, CDECLCALL, uint32_t, PhaseName_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
