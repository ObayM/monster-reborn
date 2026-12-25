#include "../decomp.h"

/* one-time static initializer: sets its guard byte and registers a cleanup/atexit callback */
GAME_FN(0x44ef10, CDECLCALL, uint32_t, StaticInit_44ef10, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard = StaticInit_Guard | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
