#include "../decomp.h"

/* sets an initialization flag and registers the callback at Static_DoNothing */
GAME_FN(0x5456a0, CDECLCALL, uint32_t, Pace_StaticInit2, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
