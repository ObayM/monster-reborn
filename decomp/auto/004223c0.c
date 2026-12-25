#include "../decomp.h"

/* one-time registration of a callback */
GAME_FN(0x4223c0, CDECLCALL, uint32_t, LanGame_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
