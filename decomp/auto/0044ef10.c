#include "../decomp.h"

/* one-time static initializer: sets its guard byte and registers a cleanup/atexit callback */
GAME_FN(0x44ef10, CDECLCALL, uint32_t, StaticInit_44ef10, (void)) {
    if ((GAME_VAR(uint8_t, StaticInit_Guard) & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = GAME_VAR(uint8_t, StaticInit_Guard) | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
