#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x54b740, CDECLCALL, uint32_t, MovieRef_StaticInit1, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
