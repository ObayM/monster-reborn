#include "../decomp.h"

/* sets a one-time initialization flag, then invokes Static_DoNothing through Exit_Register */
GAME_FN(0x54d6e0, CDECLCALL, uint32_t, SurfaceFactory_StaticInit2, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
