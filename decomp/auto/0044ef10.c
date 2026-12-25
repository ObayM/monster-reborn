#include "../decomp.h"

/* one-time static initializer: sets its guard byte and registers a cleanup/atexit callback */
GAME_FN(0x44ef10, CDECLCALL, uint32_t, MenuSound_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard = StaticInit_Guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
