#include "../decomp.h"

/* sets an initialization flag and registers the callback at Static_DoNothing */
GAME_FN(0x5456a0, CDECLCALL, uint32_t, Pace_StaticInit2, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
